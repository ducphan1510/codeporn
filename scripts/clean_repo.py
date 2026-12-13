#!/usr/bin/env python3
from __future__ import annotations

import argparse
import json
import os
import re
import shutil
import subprocess
import sys
import urllib.parse
import urllib.request
from dataclasses import dataclass
from pathlib import Path
from typing import Dict, List, Optional, Tuple

CYRILLIC_RE = re.compile(r"[\u0400-\u04FF]")
CODE_EXTS = {".cpp", ".cc", ".cxx", ".c", ".py", ".java", ".rs", ".go", ".kt", ".js", ".ts"}
IGNORED_DIRS = {".git", ".github", ".vscode", ".cph", "scripts", "__pycache__"}

CF_CONTEST_DIR_RE = re.compile(r"^(\d+)$")
CF_PROB_DIR_RE = re.compile(r"^([A-Za-z][A-Za-z0-9]*)\s*-\s*(.+)$")
CF_RATING_PROB_DIR_RE = re.compile(r"^(\d+)_([A-Za-z][A-Za-z0-9]*)\s*-\s*(.+)$")
CF_COMPACT_ID_RE = re.compile(r"^(\d+)([A-Za-z][A-Za-z0-9]*)$")
VJ_CONTEST_PROB_RE = re.compile(r"^[A-Za-z0-9]+_([A-Za-z0-9]+)-(.+)$")

BROKEN_NEWLINE_RE = re.compile(r"'\r?\n'")


@dataclass
class SubmissionItem:
    rel_path: Path
    abs_path: Path
    folder: Path
    oj: str
    contest_id: str
    index: str
    prob_key: str
    canonical_key: Tuple[str, str, str]
    ext: str
    commit_ts: int
    has_broken_newline: bool
    size: int


def sanitize_filename(name: str) -> str:
    cleaned = re.sub(r'[\\/:*?"<>|]+', "_", name).strip()
    cleaned = re.sub(r"\s+", " ", cleaned)
    return cleaned.strip(".") or "Unknown"


def fetch_cf_english_catalog() -> Dict[Tuple[str, str], dict]:
    url = "https://codeforces.com/api/problemset.problems?lang=en"
    req = urllib.request.Request(url, headers={"User-Agent": "repo-cleaner/1.0"})
    with urllib.request.urlopen(req, timeout=20) as resp:
        data = json.loads(resp.read().decode("utf-8"))
    if data.get("status") != "OK":
        raise RuntimeError(f"Codeforces API returned status={data.get('status')}")
    catalog: Dict[Tuple[str, str], dict] = {}
    for p in data["result"]["problems"]:
        cid = str(p.get("contestId", ""))
        idx = str(p.get("index", "")).upper()
        if cid and idx:
            catalog[(cid, idx)] = {
                "name": str(p.get("name", "")).strip(),
                "rating": p.get("rating"),
                "tags": list(p.get("tags") or []),
            }
    return catalog


def git_last_commit_ts(repo_root: Path, rel_path: Path) -> int:
    try:
        out = subprocess.check_output(
            ["git", "-C", str(repo_root), "log", "-1", "--format=%ct", "--", rel_path.as_posix()],
            stderr=subprocess.DEVNULL,
            text=True,
        ).strip()
        return int(out) if out else 0
    except Exception:
        return 0


def parse_problem_identity(rel_path: Path) -> Optional[Tuple[str, str, str, str]]:
    parts = rel_path.parts
    if not parts:
        return None

    if len(parts) >= 3 and CF_CONTEST_DIR_RE.match(parts[0]):
        m = CF_PROB_DIR_RE.match(parts[1])
        if m:
            cid = parts[0]
            idx = m.group(1).upper()
            return ("CodeForces", cid, idx, f"{cid}{idx}")

    if len(parts) >= 3 and (parts[0].isdigit() or parts[0].lower() == "unrated"):
        m = CF_RATING_PROB_DIR_RE.match(parts[1])
        if m:
            cid = m.group(1)
            idx = m.group(2).upper()
            return ("CodeForces", cid, idx, f"{cid}{idx}")

    if len(parts) >= 4 and parts[0].lower() == "vjudge":
        if parts[1].lower().startswith("contest_"):
            m = VJ_CONTEST_PROB_RE.match(parts[2])
            if m:
                oj = m.group(1)
                pid = m.group(2)
                if oj.lower() in {"codeforces", "cf"}:
                    cm = CF_COMPACT_ID_RE.match(pid)
                    if cm:
                        return ("CodeForces", cm.group(1), cm.group(2).upper(), f"{cm.group(1)}{cm.group(2).upper()}")
                return (oj, "", pid, f"{oj}-{pid}")
            return ("VJudge", parts[1], parts[2], f"{parts[1]}/{parts[2]}")
        else:
            oj = parts[1]
            pid = parts[2]
            if oj.lower() in {"codeforces", "cf"}:
                cm = CF_COMPACT_ID_RE.match(pid)
                if cm:
                    return ("CodeForces", cm.group(1), cm.group(2).upper(), f"{cm.group(1)}{cm.group(2).upper()}")
            return (oj, "", pid, f"{oj}-{pid}")

    stem = rel_path.stem
    m = re.match(r"^(\d+)([A-Za-z][A-Za-z0-9]?)(?:[_\-\s].*)?$", stem)
    if m:
        cid = m.group(1)
        idx = m.group(2).upper()
        return ("CodeForces", cid, idx, f"{cid}{idx}")

    return None


def discover_submissions(repo_root: Path) -> List[SubmissionItem]:
    items: List[SubmissionItem] = []
    for root, dirs, files in os.walk(repo_root):
        dirs[:] = [d for d in dirs if d not in IGNORED_DIRS]
        for fname in files:
            fpath = Path(root) / fname
            if fpath.suffix.lower() not in CODE_EXTS:
                continue
            rel = fpath.relative_to(repo_root)
            ident = parse_problem_identity(rel)
            if not ident:
                continue
            oj, cid, idx, prob_key = ident
            raw = fpath.read_text(encoding="utf-8", errors="replace")
            canonical_key = (oj.lower(), cid, idx.upper() if oj == "CodeForces" else idx)
            items.append(
                SubmissionItem(
                    rel_path=rel,
                    abs_path=fpath,
                    folder=fpath.parent,
                    oj=oj,
                    contest_id=cid,
                    index=idx,
                    prob_key=prob_key,
                    canonical_key=canonical_key,
                    ext=fpath.suffix.lower(),
                    commit_ts=git_last_commit_ts(repo_root, rel),
                    has_broken_newline=bool(BROKEN_NEWLINE_RE.search(raw)),
                    size=len(raw),
                )
            )
    return items


def choose_best_submission(group: List[SubmissionItem]) -> SubmissionItem:
    def score(item: SubmissionItem):
        has_cyrillic = bool(CYRILLIC_RE.search(item.rel_path.as_posix()))
        return (
            item.commit_ts,
            0 if item.has_broken_newline else 1,
            0 if has_cyrillic else 1,
            item.size,
        )

    return max(group, key=score)


def prune_empty_parents(path: Path, stop_at: Path) -> None:
    cur = path
    while cur != stop_at and cur.is_relative_to(stop_at):
        try:
            if cur.exists() and cur.is_dir() and not any(cur.iterdir()):
                cur.rmdir()
                cur = cur.parent
            else:
                break
        except OSError:
            break


def build_root_readme(repo_root: Path, entries: List[dict]) -> str:
    cf_entries = [e for e in entries if e["oj"] == "CodeForces"]
    other_entries = [e for e in entries if e["oj"] != "CodeForces"]

    cf_entries.sort(key=lambda e: (int(e["contest_id"]) if e["contest_id"].isdigit() else 0, e["index"]))
    other_entries.sort(key=lambda e: (e["oj"].lower(), e["prob_key"].lower()))

    lines = [
        "# Competitive Programming Solutions",
        "",
        "> Auto-cleaned & indexed in English by `clean_repo.py`.",
        "",
        "## Stats",
        "",
        "| Total Unique Problems | Codeforces | Other OJs (VJudge) |",
        "|---|---|---|",
        f"| {len(entries)} | {len(cf_entries)} | {len(other_entries)} |",
        "",
    ]

    if cf_entries:
        lines += [
            "## Codeforces",
            "",
            "| # | Problem | Rating | Tags | Solution |",
            "|---|---|---|---|---|",
        ]
        for e in cf_entries:
            cf_url = f"https://codeforces.com/contest/{e['contest_id']}/problem/{e['index']}"
            rel_encoded = "/".join(urllib.parse.quote(p) for p in e["rel_path"].parts)
            rating = str(e["rating"]) if e["rating"] is not None else "Unrated"
            tags = ", ".join(f"`{t}`" for t in e["tags"][:4]) if e["tags"] else "-"
            lines.append(
                f"| {e['prob_key']} | [{e['title']}]({cf_url}) | {rating} | {tags} | [{e['rel_path'].name}]({rel_encoded}) |"
            )
        lines.append("")

    if other_entries:
        lines += [
            "## Other OJs (VJudge)",
            "",
            "| OJ | Problem | Solution |",
            "|---|---|---|",
        ]
        for e in other_entries:
            rel_encoded = "/".join(urllib.parse.quote(p) for p in e["rel_path"].parts)
            lines.append(f"| {e['oj']} | {e['title']} | [{e['rel_path'].name}]({rel_encoded}) |")
        lines.append("")

    return "\n".join(lines)


def main() -> int:
    parser = argparse.ArgumentParser(description="Deduplicate and rename Codeforces/VJudge solutions to English.")
    parser.add_argument("--repo", default=".", help="Path to git repository (default: current directory)")
    parser.add_argument("--apply", action="store_true", help="Apply renames, deduplication, and README updates")
    parser.add_argument("--no-fix-newlines", action="store_true", help="Do not auto-repair CFPusher broken newline literals")
    parser.add_argument("--no-readme", action="store_true", help="Do not rebuild root README.md")
    args = parser.parse_args()

    repo_root = Path(args.repo).resolve()
    dry_run = not args.apply

    print(f"Scanning repository: {repo_root} ({'DRY-RUN' if dry_run else 'APPLY'})")
    cf_catalog = fetch_cf_english_catalog()
    print(f"Loaded {len(cf_catalog)} English Codeforces problems from API.")

    submissions = discover_submissions(repo_root)
    groups: Dict[Tuple[str, str, str], List[SubmissionItem]] = {}
    for item in submissions:
        groups.setdefault(item.canonical_key, []).append(item)

    actions = 0
    final_entries: List[dict] = []

    for key, group in sorted(groups.items()):
        winner = choose_best_submission(group)
        dups = [g for g in group if g.abs_path != winner.abs_path]

        if winner.oj == "CodeForces" and (winner.contest_id, winner.index) in cf_catalog:
            meta = cf_catalog[(winner.contest_id, winner.index)]
            eng_name = meta["name"]
            safe_eng = sanitize_filename(eng_name)
            target_dir = repo_root / winner.contest_id / f"{winner.index} - {safe_eng}"
            target_file = target_dir / f"solution{winner.ext}"
            title = eng_name
            rating = meta["rating"]
            tags = meta["tags"]
        else:
            target_dir = winner.folder
            target_file = winner.abs_path
            title = winner.prob_key
            rating = None
            tags = []

        for dup in dups:
            actions += 1
            print(f"[DUPLICATE] Remove {dup.rel_path.as_posix()} (keeping {winner.rel_path.as_posix()})")
            if not dry_run:
                if dup.abs_path.exists():
                    dup.abs_path.unlink()
                dup_readme = dup.folder / "README.md"
                if dup_readme.exists() and dup.folder != target_dir:
                    dup_readme.unlink()
                prune_empty_parents(dup.folder, repo_root)

        if winner.abs_path != target_file:
            actions += 1
            reason = "RUSSIAN->EN" if CYRILLIC_RE.search(winner.rel_path.as_posix()) else "NORMALIZE"
            print(f"[{reason}] {winner.rel_path.as_posix()} -> {target_file.relative_to(repo_root).as_posix()}")
            if not dry_run:
                target_dir.mkdir(parents=True, exist_ok=True)
                shutil.move(str(winner.abs_path), str(target_file))
                old_readme = winner.folder / "README.md"
                if old_readme.exists():
                    txt = old_readme.read_text(encoding="utf-8", errors="replace")
                    if winner.oj == "CodeForces" and title:
                        txt = re.sub(
                            r"<h2>.*?</h2>",
                            f'<h2><a href="https://codeforces.com/contest/{winner.contest_id}/problem/{winner.index}" target="_blank" rel="noopener noreferrer">{winner.contest_id}{winner.index} — {title}</a></h2>',
                            txt,
                            count=1,
                            flags=re.S,
                        )
                    (target_dir / "README.md").write_text(txt, encoding="utf-8")
                    old_readme.unlink(missing_ok=True)
                prune_empty_parents(winner.folder, repo_root)

        active_file = winner.abs_path if dry_run else target_file
        if not args.no_fix_newlines and active_file.exists():
            src = active_file.read_text(encoding="utf-8", errors="replace")
            fixed = BROKEN_NEWLINE_RE.sub(r"'\\n'", src)
            if fixed != src:
                actions += 1
                print(f"[FIX-NEWLINE] Repair broken '\\n' in {target_file.relative_to(repo_root).as_posix()}")
                if not dry_run:
                    active_file.write_text(fixed, encoding="utf-8")

        final_entries.append(
            {
                "oj": winner.oj,
                "contest_id": winner.contest_id,
                "index": winner.index,
                "prob_key": winner.prob_key,
                "title": title,
                "rating": rating,
                "tags": tags,
                "rel_path": target_file.relative_to(repo_root),
            }
        )

    if not args.no_readme:
        new_readme = build_root_readme(repo_root, final_entries)
        readme_path = repo_root / "README.md"
        old_readme = readme_path.read_text(encoding="utf-8", errors="replace") if readme_path.exists() else ""
        if new_readme != old_readme:
            actions += 1
            print(f"[README] Rebuild root README.md ({len(final_entries)} unique problems in English)")
            if not dry_run:
                readme_path.write_text(new_readme, encoding="utf-8")

    print(f"Done. Planned/applied actions: {actions}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
