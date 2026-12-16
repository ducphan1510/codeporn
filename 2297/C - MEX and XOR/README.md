<h2><a href="https://codeforces.com/contest/2297/problem/C" target="_blank" rel="noopener noreferrer">2297C — MEX and XOR</a></h2>

| | |
|---|---|
| **Difficulty** | Unrated |
| **Language** | C++23 (GCC 14-64, msys2) |
| **Verdict** | ✅ Accepted |
| **Problem Link** | [Codeforces 2297C](https://codeforces.com/contest/2297/problem/C) |

## Topics
_No tags available_

---

## Problem Statement

<div class="header"><div class="title">C. MEX and XOR</div><div class="time-limit"><div class="property-title">time limit per test</div>2 seconds</div><div class="memory-limit"><div class="property-title">memory limit per test</div>256 megabytes</div><div class="input-file input-standard"><div class="property-title">input</div>standard input</div><div class="output-file output-standard"><div class="property-title">output</div>standard output</div></div><div><p>  </p><p>We call an array <span class="tex-font-style-it">good</span> if the $$$\operatorname{xor}$$$$$$^{\text{∗}}$$$ of all its elements is equal to the $$$\operatorname{mex}$$$$$$^{\text{†}}$$$ of all its elements.</p><p>You are given an integer $$$n$$$. Consider the array of integers $$$0, 1, \ldots, n - 1$$$. Determine the minimum number of elements that can be removed from it so that it becomes <span class="tex-font-style-it">good</span>.</p><div class="statement-footnote"><p>$$$^{\text{∗}}$$$$$$\operatorname{xor}$$$ of all elements of the set of numbers $$$c_1, c_2, \ldots, c_n$$$ is $$$c_1 \oplus c_2 \oplus \ldots \oplus c_n$$$, where $$$\oplus$$$ denotes the <a href="https://en.wikipedia.org/wiki/Bitwise_operation#XOR">bitwise XOR operation</a>. For an empty set of numbers, their $$$\operatorname{xor}$$$ is equal to $$$0$$$.</p><p>$$$^{\text{†}}$$$The minimum excluded (MEX) of a collection of integers $$$c_1, c_2, \ldots, c_k$$$ is defined as the smallest non-negative integer $$$x$$$ which does not occur in the collection $$$c$$$.</p></div></div><div class="input-specification"><div class="section-title">Input</div><p>Each test contains multiple test cases. The first line contains the number of test cases $$$t$$$ ($$$1 \le t \le 10^4$$$). The description of the test cases follows.</p><p>The only line of each test case contains a single integer $$$n$$$ ($$$1 \leq n \leq 10^9$$$) — the length of the initial array.</p></div><div class="output-specification"><div class="section-title">Output</div><p>For each test case, output a single integer — the minimum number of elements that need to be removed from the array so that it becomes <span class="tex-font-style-it">good</span>.</p></div><div class="sample-tests"><div class="section-title">Example</div><div class="sample-test"><div class="input"><div class="title">Input<div title="Copy" data-clipboard-target="#id0086905487174086" id="id0025011394850014157" class="input-output-copier">Copy</div></div><pre data-content="4
1
2
3
4
" id="id0086905487174086"><div class="test-example-line test-example-line-even test-example-line-0">4</div><div class="test-example-line test-example-line-odd test-example-line-1">1</div><div class="test-example-line test-example-line-even test-example-line-2">2</div><div class="test-example-line test-example-line-odd test-example-line-3">3</div><div class="test-example-line test-example-line-even test-example-line-4">4</div></pre></div><div class="output"><div class="title">Output<div title="Copy" data-clipboard-target="#id002318173976452904" id="id0008530106769625456" class="input-output-copier">Copy</div></div><pre data-content="1
2
0
1
" id="id002318173976452904"><div class="test-example-line test-example-line-odd test-example-line-1">1</div><div class="test-example-line test-example-line-even test-example-line-2">2</div><div class="test-example-line test-example-line-odd test-example-line-3">0</div><div class="test-example-line test-example-line-even test-example-line-4">1</div></pre></div></div></div><div class="note"><div class="section-title">Note</div><p>In the first test case, for the array $$$[0]$$$, the value of $$$\operatorname{xor}$$$ is $$$0$$$, and $$$\operatorname{mex}$$$ is $$$1$$$. After removing the only element, both values become $$$0$$$, so the answer is $$$1$$$.</p><p>In the second test case, for the array $$$[0, 1]$$$, the values of $$$\operatorname{xor}$$$ and $$$\operatorname{mex}$$$ are $$$1$$$ and $$$2$$$, respectively. If one element is removed, two arrays are possible: $$$[0]$$$ and $$$[1]$$$. In the first case, the values of $$$\operatorname{xor}$$$ and $$$\operatorname{mex}$$$ are $$$0$$$ and $$$1$$$, and in the second case they are $$$1$$$ and $$$0$$$, respectively. Therefore, both elements must be removed.</p><p>In the third test case, the values of $$$\operatorname{xor}$$$ and $$$\operatorname{mex}$$$ are $$$3$$$, so no elements need to be removed.</p></div>