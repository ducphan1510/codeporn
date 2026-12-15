<h2><a href="https://codeforces.com/contest/2297/problem/B" target="_blank" rel="noopener noreferrer">2297B — Разрез по НОД</a></h2>

| | |
|---|---|
| **Difficulty** | Unrated |
| **Language** | C++23 (GCC 14-64, msys2) |
| **Verdict** | ✅ Accepted |
| **Problem Link** | [Codeforces 2297B](https://codeforces.com/contest/2297/problem/B) |

## Topics
_No tags available_

---

## Problem Statement

<div class="header"><div class="title">B. Cut by GCD</div><div class="time-limit"><div class="property-title">time limit per test</div>1.5 seconds</div><div class="memory-limit"><div class="property-title">memory limit per test</div>256 megabytes</div><div class="input-file input-standard"><div class="property-title">input</div>standard input</div><div class="output-file output-standard"><div class="property-title">output</div>standard output</div></div><div><p> </p><p>You are given two positive integers $$$a$$$ and $$$b$$$. Find the smallest positive integer $$$c$$$ such that $$$\operatorname{gcd}(a, c) \neq \operatorname{gcd}(b, c)$$$$$$^{\text{∗}}$$$. If there is no such number, output $$$-1$$$.</p><div class="statement-footnote"><p>$$$^{\text{∗}}$$$$$$\gcd(x, y)$$$ denotes the <a href="https://en.wikipedia.org/wiki/Greatest_common_divisor">greatest common divisor (GCD)</a> of integers $$$x$$$ and $$$y$$$.</p></div></div><div class="input-specification"><div class="section-title">Input</div><p>Each test contains multiple test cases. The first line contains the number of test cases $$$t$$$ ($$$1 \le t \le 100$$$). The description of the test cases follows.</p><p>The only line of each test case contains two numbers $$$a$$$, $$$b$$$ ($$$1 \le a, b \le 10^9$$$).</p></div><div class="output-specification"><div class="section-title">Output</div><p>For each test case, output the answer to the problem on a separate line.</p></div><div class="sample-tests"><div class="section-title">Example</div><div class="sample-test"><div class="input"><div class="title">Input<div title="Copy" data-clipboard-target="#id008233262385349014" id="id003460001131349082" class="input-output-copier">Copy</div></div><pre data-content="9
1 1
1 2
7 49
4 6
12 24
7 13
1 4
2 10
536870912 268435456
" id="id008233262385349014"><div class="test-example-line test-example-line-even test-example-line-0">9</div><div class="test-example-line test-example-line-odd test-example-line-1">1 1</div><div class="test-example-line test-example-line-even test-example-line-2">1 2</div><div class="test-example-line test-example-line-odd test-example-line-3">7 49</div><div class="test-example-line test-example-line-even test-example-line-4">4 6</div><div class="test-example-line test-example-line-odd test-example-line-5">12 24</div><div class="test-example-line test-example-line-even test-example-line-6">7 13</div><div class="test-example-line test-example-line-odd test-example-line-7">1 4</div><div class="test-example-line test-example-line-even test-example-line-8">2 10</div><div class="test-example-line test-example-line-odd test-example-line-9">536870912 268435456</div></pre></div><div class="output"><div class="title">Output<div title="Copy" data-clipboard-target="#id007029540766303156" id="id0004018827092428234" class="input-output-copier">Copy</div></div><pre data-content="-1
2
49
3
8
7
2
5
536870912
" id="id007029540766303156"><div class="test-example-line test-example-line-odd test-example-line-1">-1</div><div class="test-example-line test-example-line-even test-example-line-2">2</div><div class="test-example-line test-example-line-odd test-example-line-3">49</div><div class="test-example-line test-example-line-even test-example-line-4">3</div><div class="test-example-line test-example-line-odd test-example-line-5">8</div><div class="test-example-line test-example-line-even test-example-line-6">7</div><div class="test-example-line test-example-line-odd test-example-line-7">2</div><div class="test-example-line test-example-line-even test-example-line-8">5</div><div class="test-example-line test-example-line-odd test-example-line-9">536870912</div></pre></div></div></div><div class="note"><div class="section-title">Note</div><p>In the first test case, $$$a = b = 1$$$, so the two GCDs are equal for every $$$c$$$.</p><p>In the second test case, both GCDs are $$$1$$$ when $$$c = 1$$$. For $$$c = 2$$$, we have $$$\operatorname{gcd}(1, 2) = 1$$$ and $$$\operatorname{gcd}(2, 2) = 2$$$, so the smallest valid value is $$$2$$$.</p></div>