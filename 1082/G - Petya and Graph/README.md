<h2><a href="https://codeforces.com/contest/1082/problem/G" target="_blank" rel="noopener noreferrer">1082G — Petya and Graph</a></h2>

| | |
|---|---|
| **Difficulty** | 2400 |
| **Language** | C++23 (GCC 14-64, msys2) |
| **Verdict** | ✅ Accepted |
| **Problem Link** | [Codeforces 1082G](https://codeforces.com/contest/1082/problem/G) |

## Topics
`flows` `graphs`

---

## Problem Statement

<div class="header"><div class="title">G. Petya and Graph</div><div class="time-limit"><div class="property-title">time limit per test</div>2 seconds</div><div class="memory-limit"><div class="property-title">memory limit per test</div>256 megabytes</div><div class="input-file input-standard"><div class="property-title">input</div>standard input</div><div class="output-file output-standard"><div class="property-title">output</div>standard output</div></div><div><p>Petya has a simple graph (that is, a graph without loops or multiple edges) consisting of $$$n$$$ vertices and $$$m$$$ edges.</p><p>The weight of the $$$i$$$-th vertex is $$$a_i$$$.</p><p>The weight of the $$$i$$$-th edge is $$$w_i$$$.</p><p>A subgraph of a graph is some set of the graph vertices and some set of the graph edges. The set of edges must meet the condition: both ends of each edge from the set must belong to the chosen set of vertices. </p><p>The weight of a subgraph is the sum of the weights of its edges, minus the sum of the weights of its vertices. You need to find the maximum weight of subgraph of given graph. <span class="tex-font-style-bf">The given graph does not contain loops and multiple edges</span>.</p></div><div class="input-specification"><div class="section-title">Input</div><p>The first line contains two numbers $$$n$$$ and $$$m$$$ ($$$1 \le n \le 10^3, 0 \le m \le 10^3$$$) - the number of vertices and edges in the graph, respectively.</p><p>The next line contains $$$n$$$ integers $$$a_1, a_2, \dots, a_n$$$ ($$$1 \le a_i \le 10^9$$$) - the weights of the vertices of the graph.</p><p>The following $$$m$$$ lines contain edges: the $$$i$$$-e edge is defined by a triple of integers $$$v_i, u_i, w_i$$$ ($$$1 \le v_i, u_i \le n, 1 \le w_i \le 10^9, v_i \neq u_i$$$). This triple means that between the vertices $$$v_i$$$ and $$$u_i$$$ there is an edge of weight $$$w_i$$$. It is guaranteed that the graph does not contain loops and multiple edges.</p></div><div class="output-specification"><div class="section-title">Output</div><p>Print one integer — the maximum weight of the subgraph of the given graph.</p></div><div class="sample-tests"><div class="section-title">Examples</div><div class="sample-test"><div class="input"><div class="title">Input<div title="Copy" data-clipboard-target="#id009803842941057841" id="id005249775964901762" class="input-output-copier">Copy</div></div><pre id="id009803842941057841">4 5
1 5 2 2
1 3 4
1 4 4
3 4 5
3 2 2
4 2 2
</pre></div><div class="output"><div class="title">Output<div title="Copy" data-clipboard-target="#id0007524793665212948" id="id007532678967587153" class="input-output-copier">Copy</div></div><pre id="id0007524793665212948">8
</pre></div><div class="input"><div class="title">Input<div title="Copy" data-clipboard-target="#id007425117153193213" id="id009001016502013047" class="input-output-copier">Copy</div></div><pre id="id007425117153193213">3 3
9 7 8
1 2 1
2 3 2
1 3 3
</pre></div><div class="output"><div class="title">Output<div title="Copy" data-clipboard-target="#id0037279204251347076" id="id00315103202850881" class="input-output-copier">Copy</div></div><pre id="id0037279204251347076">0
</pre></div></div></div><div class="note"><div class="section-title">Note</div><p>In the first test example, the optimal subgraph consists of the vertices $$${1, 3, 4}$$$ and has weight $$$4 + 4 + 5 - (1 + 2 + 2) = 8$$$. In the second test case, the optimal subgraph is empty.</p></div>