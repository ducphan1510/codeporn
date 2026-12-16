<h2><a href="https://codeforces.com/contest/2297/problem/A" target="_blank" rel="noopener noreferrer">2297A — Insert a Number</a></h2>

| | |
|---|---|
| **Difficulty** | Unrated |
| **Language** | C++23 (GCC 14-64, msys2) |
| **Verdict** | ✅ Accepted |
| **Problem Link** | [Codeforces 2297A](https://codeforces.com/contest/2297/problem/A) |

## Topics
_No tags available_

---

## Problem Statement

<div class="header"><div class="title">A. Insert a Number</div><div class="time-limit"><div class="property-title">time limit per test</div>1 second</div><div class="memory-limit"><div class="property-title">memory limit per test</div>256 megabytes</div><div class="input-file input-standard"><div class="property-title">input</div>standard input</div><div class="output-file output-standard"><div class="property-title">output</div>standard output</div></div><div><p>You are given an array $$$a_1, a_2, \ldots, a_n$$$ and an integer $$$x$$$.</p><p>Define the cost of an array as the sum of the maximums of all its non-empty prefixes. For example, the cost of the array $$$[2, 1, 4]$$$ is $$$\max(2) + \max(2, 1) + \max(2, 1, 4) = 2 + 2 + 4 = 8$$$.</p><p>For each $$$i$$$ from $$$1$$$ to $$$n$$$, you need to independently solve the following problem:</p><ul><li> Consider the array $$$a_1, a_2, \ldots, a_i$$$. You must insert the number $$$x$$$ exactly once, at any position in this array (including the beginning or the end). Find the maximum possible cost of the array after the insertion.</li></ul></div><div class="input-specification"><div class="section-title">Input</div><p>Each test contains multiple test cases. The first line contains the number of test cases $$$t$$$ ($$$1 \le t \le 100$$$). The description of the test cases follows.</p><p>The first line of each test case contains two integers $$$n$$$ and $$$x$$$ ($$$1 \le n \le 100$$$, $$$1 \le x \le 10^6$$$).</p><p>The second line contains $$$n$$$ integers $$$a_1, a_2, \ldots, a_n$$$ ($$$1 \le a_i \le 10^6$$$).</p></div><div class="output-specification"><div class="section-title">Output</div><p>For each test case, output $$$n$$$ integers $$$c_1, c_2, \ldots, c_n$$$, where $$$c_i$$$ is the maximum possible cost of the array after inserting the number $$$x$$$ into the array $$$a_1, a_2, \ldots, a_i$$$.</p></div><div class="sample-tests"><div class="section-title">Example</div><div class="sample-test"><div class="input"><div class="title">Input<div title="Copy" data-clipboard-target="#id005159757031564418" id="id0030857590312109906" class="input-output-copier">Copy</div></div><pre data-content="4
1 1
1
3 2
3 2 1
4 9
7 2 6 10
7 5
1 2 3 4 5 6 7
" id="id005159757031564418"><div class="test-example-line test-example-line-even test-example-line-0">4</div><div class="test-example-line test-example-line-odd test-example-line-1">1 1</div><div class="test-example-line test-example-line-odd test-example-line-1">1</div><div class="test-example-line test-example-line-even test-example-line-2">3 2</div><div class="test-example-line test-example-line-even test-example-line-2">3 2 1</div><div class="test-example-line test-example-line-odd test-example-line-3">4 9</div><div class="test-example-line test-example-line-odd test-example-line-3">7 2 6 10</div><div class="test-example-line test-example-line-even test-example-line-4">7 5</div><div class="test-example-line test-example-line-even test-example-line-4">1 2 3 4 5 6 7</div></pre></div><div class="output"><div class="title">Output<div title="Copy" data-clipboard-target="#id007641128508722066" id="id001336798437497866" class="input-output-copier">Copy</div></div><pre data-content="2 
6 9 12 
18 27 36 46 
10 15 20 25 30 36 43 
" id="id007641128508722066"><div class="test-example-line test-example-line-odd test-example-line-1">2 </div><div class="test-example-line test-example-line-even test-example-line-2">6 9 12 </div><div class="test-example-line test-example-line-odd test-example-line-3">18 27 36 46 </div><div class="test-example-line test-example-line-even test-example-line-4">10 15 20 25 30 36 43 </div></pre></div></div></div><div class="note"><div class="section-title">Note</div><p>In the first test case, inserting $$$1$$$ gives the array $$$[1, 1]$$$. Both non-empty prefixes have a maximum of $$$1$$$, so the cost is $$$1 + 1 = 2$$$.</p><p>In the second test case, for each prefix, we can insert $$$2$$$ immediately after $$$3$$$. Every non-empty prefix of the resulting array then has a maximum of $$$3$$$. No prefix maximum can exceed $$$3$$$, so the answers are $$$6$$$, $$$9$$$, and $$$12$$$.</p></div>