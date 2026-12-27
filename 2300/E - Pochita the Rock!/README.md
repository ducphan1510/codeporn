<h2><a href="https://codeforces.com/contest/2300/problem/E" target="_blank" rel="noopener noreferrer">2300E — Pochita the Rock!</a></h2>

| | |
|---|---|
| **Difficulty** | Unrated |
| **Language** | C++23 (GCC 14-64, msys2) |
| **Verdict** | ✅ Accepted |
| **Problem Link** | [Codeforces 2300E](https://codeforces.com/contest/2300/problem/E) |

## Topics
`data structures` `interactive` `two pointers`

---

## Problem Statement

<div class="header"><div class="title">E. Pochita the Rock!</div><div class="time-limit"><div class="property-title">time limit per test</div>3 seconds</div><div class="memory-limit"><div class="property-title">memory limit per test</div>256 megabytes</div><div class="input-file input-standard"><div class="property-title">input</div>standard input</div><div class="output-file output-standard"><div class="property-title">output</div>standard output</div></div><div><p><span class="tex-font-style-bf">This is an interactive problem.</span></p><p>Pochita has a hidden permutation$$$^{\text{∗}}$$$ $$$p$$$ of length $$$n$$$.</p><p>In each query, you may choose two distinct indices $$$i$$$ and $$$j$$$ ($$$1 \le i,j \le n$$$, $$$i \ne j$$$). The interactor will tell you whether $$$p_i+p_j \gt n$$$.</p><p>Your task is to find the index $$$i$$$ such that $$$p_i=n$$$ using at most $$$2n$$$ queries.</p><div class="statement-footnote"><p>$$$^{\text{∗}}$$$A permutation of length $$$n$$$ is an array consisting of $$$n$$$ distinct integers from $$$1$$$ to $$$n$$$ in arbitrary order. For example, $$$[2,3,1,5,4]$$$ is a permutation, but $$$[1,2,2]$$$ and $$$[1,3,4]$$$ are not permutations.</p></div></div><div class="input-specification"><div class="section-title">Input</div><p>Each test contains multiple test cases. The first line contains the number of test cases $$$t$$$ ($$$1 \le t \le 5000$$$). The description of the test cases follows.</p><p>Each test case consists of a single line containing a single integer $$$n$$$ ($$$3 \le n \le 2 \cdot 10^4$$$) — the length of the permutation $$$p$$$.</p><p>It is guaranteed that the sum of $$$n$$$ over all test cases does not exceed $$$2 \cdot 10^4$$$.</p></div><div><div class="section-title">Interaction</div><p>For each test case, first read $$$n$$$. Then you may make at most $$$2n$$$ queries. The interactor is <span class="tex-font-style-bf">non-adaptive</span>. The permutation $$$p$$$ is fixed before interaction begins for each test case and does not change in response to your queries.</p><p>To make a query, output a line in the following format: </p><ul> <li> <span class="tex-font-style-tt">?</span> $$$i \; j$$$ </li></ul> where $$$1 \le i, j \le n$$$ and $$$i \ne j$$$.<p>Then read a single integer $$$r \in \{0, 1\}$$$ — the answer to your query. Here, $$$r = 1$$$ if $$$p_i + p_j  \gt  n$$$, and $$$r = 0$$$ otherwise.</p><p>If you make an invalid query or exceed the query limit, the interactor will output <span class="tex-font-style-tt">-1</span> and terminate immediately. In this case, your program should also terminate immediately to receive the <span class="tex-font-style-tt">Wrong Answer</span> verdict; otherwise, you may get an arbitrary verdict.</p><p>When you have found the index $$$i$$$ such that $$$p_i = n$$$, output a line in the following format: </p><ul> <li> <span class="tex-font-style-tt">!</span> $$$i$$$ </li></ul> Outputting the answer does not count toward the query limit. There is no separate acknowledgment after a correct answer; if there is another test case, immediately read $$$n$$$ for it, or terminate if it was the last one. If your answer is incorrect, the interactor will terminate and you will get <span class="tex-font-style-tt">Wrong Answer</span>.<p>After printing a query or the answer, do not forget to output the end of line and flush the output. Otherwise, you will get <span class="tex-font-style-tt">Idleness limit exceeded</span>. To do this, use: </p><ul> <li> <span class="tex-font-style-tt">fflush(stdout)</span> or <span class="tex-font-style-tt">cout.flush()</span> in C++; </li><li> <span class="tex-font-style-tt">System.out.flush()</span> in Java; </li><li> <span class="tex-font-style-tt">flush(output)</span> in Pascal; </li><li> <span class="tex-font-style-tt">sys.stdout.flush()</span> in Python; </li><li> see the documentation for other languages. </li></ul><p><span class="tex-font-style-bf">Hacks</span></p><p>To hack, use the following format.</p><p>The first line should contain a single integer $$$t$$$ satisfying $$$1 \le t \le 5000$$$ — the number of test cases.</p><p>The first line of each test case should contain a single integer $$$n$$$ satisfying $$$3 \le n \le 2 \cdot 10^4$$$ — the length of the permutation $$$p$$$.</p><p>The second line of each test case should contain $$$n$$$ distinct integers $$$p_1, p_2, \ldots, p_n$$$ from $$$1$$$ to $$$n$$$ — the hidden permutation.</p><p>The sum of $$$n$$$ over all test cases should not exceed $$$2 \cdot 10^4$$$.</p></div><div class="sample-tests"><div class="section-title">Example</div><div class="sample-test"><div class="interaction-log interactionLog"><div class="title">Interaction log<div title="Copy" data-clipboard-target="#id007069545395889066" id="id006625544991575676" class="input-output-copier">Copy</div></div><pre data-content="< 2
< 3
> ? 1 2
< 1
> ? 1 3
< 0
> ! 2
< 4
> ? 1 2
< 1
> ? 1 3
< 1
> ? 1 4
< 1
> ! 1" id="id007069545395889066"><span class="interaction-log-line IN"><span class="direction" title="input">< </span>2</span>
<span class="interaction-log-line IN"><span class="direction" title="input">< </span>3</span>
<span class="interaction-log-line OUT"><span class="direction" title="output">> </span>? 1 2</span>
<span class="interaction-log-line IN"><span class="direction" title="input">< </span>1</span>
<span class="interaction-log-line OUT"><span class="direction" title="output">> </span>? 1 3</span>
<span class="interaction-log-line IN"><span class="direction" title="input">< </span>0</span>
<span class="interaction-log-line OUT"><span class="direction" title="output">> </span>! 2</span>
<span class="interaction-log-line IN"><span class="direction" title="input">< </span>4</span>
<span class="interaction-log-line OUT"><span class="direction" title="output">> </span>? 1 2</span>
<span class="interaction-log-line IN"><span class="direction" title="input">< </span>1</span>
<span class="interaction-log-line OUT"><span class="direction" title="output">> </span>? 1 3</span>
<span class="interaction-log-line IN"><span class="direction" title="input">< </span>1</span>
<span class="interaction-log-line OUT"><span class="direction" title="output">> </span>? 1 4</span>
<span class="interaction-log-line IN"><span class="direction" title="input">< </span>1</span>
<span class="interaction-log-line OUT"><span class="direction" title="output">> </span>! 1</span></pre></div></div></div><div class="note"><div class="section-title">Note</div><p>In the first test case, the hidden permutation is $$$p = [2, 3, 1]$$$. </p><ul> <li> The query <span class="tex-font-style-tt">? 1 2</span> returns $$$1$$$ because $$$p_1 + p_2 = 2 + 3 = 5  \gt  3$$$. </li><li> The query <span class="tex-font-style-tt">? 1 3</span> returns $$$0$$$ because $$$p_1 + p_3 = 2 + 1 = 3 \le 3$$$. </li></ul> From these two answers, we can uniquely determine that $$$p_2 = 3$$$, so we output <span class="tex-font-style-tt">! 2</span>.<p>In the second test case, the hidden permutation is $$$p = [4, 2, 1, 3]$$$. Since $$$p_1 + p_i  \gt  4$$$ for all $$$i \in \{2, 3, 4\}$$$, we must have $$$p_1 = 4$$$, so we output <span class="tex-font-style-tt">! 1</span>.</p></div>