<h2><a href="https://codeforces.com/contest/2293/problem/C" target="_blank" rel="noopener noreferrer">2293C — Подходящие пары</a></h2>

| | |
|---|---|
| **Difficulty** | Unrated |
| **Language** | C++23 (GCC 14-64, msys2) |
| **Verdict** | ✅ Accepted |
| **Problem Link** | [Codeforces 2293C](https://codeforces.com/contest/2293/problem/C) |

## Topics
`data structures` `implementation` `math` `two pointers`

---

## Problem Statement

<div class="header"><div class="title">C. Suitable Pairs</div><div class="time-limit"><div class="property-title">time limit per test</div>2 seconds</div><div class="memory-limit"><div class="property-title">memory limit per test</div>512 megabytes</div><div class="input-file input-standard"><div class="property-title">input</div>standard input</div><div class="output-file output-standard"><div class="property-title">output</div>standard output</div></div><div><p>You are given an array of integers $$$a$$$ of length $$$n$$$.</p><p>A pair of indices $$$(i, j)$$$ ($$$1 \le i  \lt  j \le n$$$) is called <span class="tex-font-style-it">suitable</span> if both of the following conditions hold: </p><ol> <li> $$$a_i = a_j$$$; </li><li> All elements of the subarray $$$a_{i+1}, a_{i+2}, \dots, a_{j-1}$$$ are pairwise distinct (if $$$j = i + 1$$$, the subarray is empty, and the condition is considered satisfied). Note that this subarray does not include the elements $$$a_i$$$ and $$$a_j$$$. </li></ol><p>Find the number of suitable pairs $$$(i, j)$$$ in the given array.</p></div><div class="input-specification"><div class="section-title">Input</div><p>The first line contains an integer $$$t$$$ ($$$1 \le t \le 10^4$$$) — the number of test cases.</p><p>The first line of each test case contains a single integer $$$n$$$ ($$$2 \le n \le 2 \cdot 10^5$$$) — the length of the array $$$a$$$.</p><p>The second line of each test case contains $$$n$$$ integers $$$a_1, a_2, \dots, a_n$$$ ($$$1 \le a_i \le 10^9$$$) — the elements of the array.</p><p>Additional constraint on the input: the sum of $$$n$$$ over all test cases does not exceed $$$2 \cdot 10^5$$$.</p></div><div class="output-specification"><div class="section-title">Output</div><p>For each test case, print a single integer — the number of suitable pairs $$$(i, j)$$$.</p></div><div class="sample-tests"><div class="section-title">Example</div><div class="sample-test"><div class="input"><div class="title">Input<div title="Copy" data-clipboard-target="#id003602773332608499" id="id007089473985712657" class="input-output-copier">Copy</div></div><pre data-content="3
5
1 2 1 3 2
4
1 2 2 1
5
1 2 3 4 1
" id="id003602773332608499"><div class="test-example-line test-example-line-even test-example-line-0">3</div><div class="test-example-line test-example-line-odd test-example-line-1">5</div><div class="test-example-line test-example-line-odd test-example-line-1">1 2 1 3 2</div><div class="test-example-line test-example-line-even test-example-line-2">4</div><div class="test-example-line test-example-line-even test-example-line-2">1 2 2 1</div><div class="test-example-line test-example-line-odd test-example-line-3">5</div><div class="test-example-line test-example-line-odd test-example-line-3">1 2 3 4 1</div></pre></div><div class="output"><div class="title">Output<div title="Copy" data-clipboard-target="#id0041916420593002857" id="id007657435432368026" class="input-output-copier">Copy</div></div><pre data-content="2
1
1
" id="id0041916420593002857"><div class="test-example-line test-example-line-odd test-example-line-1">2</div><div class="test-example-line test-example-line-even test-example-line-2">1</div><div class="test-example-line test-example-line-odd test-example-line-3">1</div></pre></div></div></div><div class="note"><div class="section-title">Note</div><p>In the first test case, there are $$$2$$$ suitable pairs of indices: </p><ul> <li> $$$(1, 3)$$$: $$$a_1 = a_3 = 1$$$, and the subarray between them ($$$[2]$$$) consists of pairwise distinct elements. </li><li> $$$(2, 5)$$$: $$$a_2 = a_5 = 2$$$, and the subarray between them ($$$[1, 3]$$$) consists of pairwise distinct elements. </li></ul><p>In the second test case, there is only $$$1$$$ suitable pair of indices: </p><ul> <li> $$$(2, 3)$$$: $$$a_2 = a_3 = 2$$$, and the subarray between them is empty, so the condition is satisfied. </li><li> Note that $$$(1, 4)$$$ is not suitable because although $$$a_1 = a_4 = 1$$$, the subarray between them ($$$[2, 2]$$$) contains two equal elements. </li></ul><p>In the third test case, there is $$$1$$$ suitable pair of indices: </p><ul> <li> $$$(1, 5)$$$: $$$a_1 = a_5 = 1$$$, and all elements strictly between them ($$$[2, 3, 4]$$$) are pairwise distinct. </li></ul></div>