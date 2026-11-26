# CS4071 Design & Analysis of Algorithms: Pre-Semester Prep Guide

Sources: `CS4071_algs_syllabus_summer2026.pdf` (Syllabus), `example-Assignment_1a.pdf` (A1a), `example-Count_On_It.ipynb` (Notebook).

**Evidence tags used throughout**

- **[D] Direct evidence.** Stated in one of the three files. Each one points to its location.
- **[I] Reasonable inference.** Follows from the evidence plus normal course practice.
- **[S] Speculation.** An educated guess. Confirm it in week 1.

> Caveat: the syllabus is for **Summer 2026** (a compressed term of about 13 weeks). The folder name suggests you are taking it in **Spring 2027**, which will probably run about 15 weeks at a slower pace. Topics should be the same. Dates and pacing will differ. [I]

---

## TL;DR (the TA version)

1. **This is a proof course that also has coding, not the other way around.** A1a is all proofs. The notebook is graded 50% on code quality and testing and 50% on the plot and the writing. Correct output alone earns very few points. [D]
2. **The most valuable skill is writing a short, rigorous argument for an asymptotic bound: find c and n₀, then prove it holds, by induction when asked.** It shows up in 5 of A1a's 6 problems. [D]
3. **Tests are open-book** [D]. Memorizing has almost no value. What matters is being fluent and fast with proof templates, recurrences and algorithm traces, plus having a well-organized notes index.
4. **Points are easy to get if you take the rubric literally.** Quizzes allow 3 attempts and only your best score counts (5% that is nearly free) [D]. Assignments are graded on process, not the final answer [D]. If you get about 97% on assignments, 100% on quizzes and 90% on the project, you only need an **average of about 82% on tests** to get an A. A = 90 or above, and there are no +/- grades [D].
5. **Do not trust the provided test harness.** It accepts an empty list as "sorted" (verified below). Write your own tests against `sorted()`.

---

## Step 1: Course Analysis

### 1.1 Objectives (what you will actually be able to do)

| Stated objective [D: Syllabus p.1] | The skill it really requires |
|---|---|
| "Analysis of computing time, asymptotic notation" | Turn code into a cost function T(n), then prove T(n) ∈ O/Ω/Θ(g(n)) using the formal definition with c and n₀. |
| "Introduction to lower bound theory" | Argue that no algorithm can beat a bound, for example the Ω(n lg n) decision-tree bound for comparison sorting. This is why radix and counting sort are interesting. |
| "Induction, correctness proofs" | Weak and strong induction, plus loop invariants (CLRS uses initialization, maintenance, termination). |
| "Recurrence relations" | Solve T(n) = aT(n/b) + f(n) using substitution, recursion trees and the Master Theorem. |
| "Greedy, divide-and-conquer, dynamic programming" | Recognize which of these a new problem calls for, design it, and argue it is correct (exchange argument, optimal substructure). |
| "Graph and network algorithms" | BFS, DFS, topological sort, shortest paths, MST, and probably max-flow ("network"). |
| Time **and** memory [D: p.1, "we will study both"] | Space complexity, in-place vs. out-of-place. Counting sort's O(n+k) space is a likely test question. [I] |

### 1.2 Weekly topics [D: Syllabus p.3, "Course Outline"]

| Section | CLRS | Topics | My estimate of weeks (15-week term) [I] |
|---|---|---|---|
| 1 | Ch 1–3 (+ App. A–C, optional) | Vocabulary, growth of functions, models of computation | 2–3 |
| 2 | TBD (likely Ch 2, 4, 6–9) | Searching/sorting, recurrences, divide and conquer, linear-time sorts | 3–4 |
| 3 | TBD (likely Ch 12–13, maybe 6 heaps) | Tree algorithms | 2 |
| 4 | TBD (likely Ch 20–24) | Graph algorithms | 3 |
| 5 | TBD (Ch 14–16) | DP, greedy, amortized, **"as needed"** | 1–2 |

The words "as needed" mean DP and greedy might get compressed or partly dropped [D]. **Do not spend your prep time there first.**

The evidence on pacing: A1a (Section 1 material) was due June 19, roughly week 6 of a term that started around May 11 [D dates + I]. **The early material moves slowly, and that is when you build your advantage.**

### 1.3 Prerequisite knowledge (what is assumed but not taught)

- **Discrete math:** quantifiers ("∀n ≥ 3"), implication, proof by induction, proof by contradiction. A1a's induction problem gives you a template, but you must fill in the reasoning yourself [D].
- **Data structures:** arrays, linked lists, stacks/queues, trees, hash tables, and their basic operation costs. [I, standard prerequisite for a 4000-level course]
- **Programming:** comfortable Python. The notebook assumes list comprehensions, nested functions, type hints, f-strings and `timeit` without explaining them [D].

### 1.4 Required math

| Concept | Where it shows up |
|---|---|
| Inequalities and algebra for bounding (drop lower-order terms, pick constants) | A1a Q2–Q5 [D] |
| Logarithm rules: lg xᵃ = a lg x, change of base | A1a Q3.2 and Q3.4 give these as hints [D] |
| Summations: arithmetic Σi = n(n+1)/2, geometric Σrⁱ, harmonic ≈ ln n | Insertion sort worst case, recursion trees [I] (CLRS App. A) |
| Exponents and floors/ceilings | Radix sort: values < base^col [D: Notebook cell 26] |
| Basic probability and expectation | Randomized quicksort, bucket sort average case [I] (CLRS App. C is listed) [D] |
| Sets, relations, graphs, trees vocabulary | Sections 3–4 (CLRS App. B) [D] |
| Modular arithmetic / positional number systems | `column` = ⌊v / bᶜ⌋ mod b [D: Notebook cell 8–9] |

### 1.5 Required programming skills and tools

- **Python 3.12 or newer.** The provided `print_list` uses a nested f-string with the same quotes, `f"{... f"{x},{y}" ...}"`. That is a **SyntaxError before Python 3.12**, and it stops the whole notebook from running [D: Notebook cell 5 + I].
- **Jupyter or Google Colab** (both are mentioned). Any IDE is allowed [D: Notebook cell 1].
- **Standard library only:** `functools`, `random`, `sys`, `typing`, `timeit` [D: cell 3]. No NumPy or Pandas.
- **A plotting tool** of your choice: Excel, matplotlib, R [D: cell 30]. matplotlib inline in the notebook is the lowest-friction option. [I]
- **A way to typeset math for proof assignments.** A1a is a LaTeX-produced PDF with answer boxes [D]. Use LaTeX/Overleaf, or Markdown + LaTeX in Jupyter, or neat handwriting scanned to PDF. Submission details are "on Canvas" [D].
- **Canvas and Echo360** (lecture recordings) [D: Syllabus p.4].

### 1.6 Workload

- 3 lectures per week, plus an optional 1-hour office-hour slot called "Algorithm Addenda" [D].
- An assignment almost every week, none in week 1 or test weeks. Assignments come in two types:
  - proof sets (50 pts)
  - implement-test-benchmark notebooks (100 pts) [D]
- 3 open-book tests, a few quizzes, and one final project [D].
- **My estimate: 8–12 hours per week outside lecture**, with spikes in notebook weeks because benchmarking and the write-up take longer than coding. [I]

---

## Step 2: Reverse-Engineering the Assignments

### 2.1 What the instructor is actually grading

| Signal | Evidence | Meaning |
|---|---|---|
| "points … depend less on whether you get the correct answer and more on the **process**" | A1a p.1 [D] | Show every step, state assumptions, and name the definition you are using. A right answer with no reasoning will lose points. |
| Proof templates (P(n), Base Case, Inductive Case) are pre-filled | A1a p.2 [D] | He expects the standard induction structure, written out clearly. |
| Code: "descriptive variable names, reasonable inline documentation, **well tested**" = 50/100 | Notebook rubric [D] | Clean code and **tests you wrote yourself** are graded, not just a passing run. |
| Visualization 25 + Responses 25 | Notebook rubric [D] | **Half the coding grade is communication.** |
| "you will want to see how it stands up to the competition… 'hidden' constants" | Notebook cell 0 [D] | He cares about theory vs. practice: asymptotic order vs. real constants. |
| "I reserve the right to question you about the contents of any assignment" | Syllabus p.8 [D] | You must be able to explain every line of code you hand in. |

### 2.2 Skills matrix

| Skill | Importance (1–10) | Difficulty (1–10) | Evidence |
|---|---|---|---|
| Formal big-O: find c and n₀ and justify them | **10** | 5 | A1a Q3.1 (3n+16), Q3.2 (n lg n³), Q3.3 (7n+8), Insertion Sort (find cₜ, n₀): 30 of 50 pts [D] |
| Proof by induction (inequalities) | **9** | 6 | A1a Q1 (n² ≥ 2n+1, n ≥ 3) and Q3.3 (prove 7n+8 ≤ cn by induction): 20 pts [D]. Course description lists "Induction" [D] |
| Θ / Ω (two-sided bounds) | 8 | 6 | A1a Q3.4: Θ(logₐ n) = Θ(log_b n) [D] |
| Logarithm algebra | 8 | 4 | A1a hints "lg xᵃ = a lg x" and change of base [D] |
| Cost model: line-by-line cᵢ with T(n) | 7 | 5 | A1a "Insertion Sort", T(n) built from c₁…c₈. This is the CLRS §2.2 table (c₃ is missing because line 3 is a comment, and c₆ and c₇ vanish in the best case) [D + I] |
| Writing your own test suites | **9** | 4 | Rubric "well tested" (50 pts), plus "I suggest that you write more tests!" (cells 10 and 24) [D] |
| Counting sort (correct, stable) | 9 | 6 | Notebook `csort`, `csortc` [D] |
| Stability as a concept | 9 | 7 | `csortc` is used as a radix sort subroutine. LSD radix sort is only correct if each pass is stable [D task + I] |
| LSD radix sort | 8 | 5 | Notebook `radixsort` [D] |
| Digit extraction with integer `//` and `%` in base b | 7 | 3 | `column`, base 10–19 tests [D] |
| Translating CLRS pseudocode (1-indexed) to Python (0-indexed) | 8 | 5 | Textbook is CLRS [D]. Notebook is 0-indexed Python [D]. The off-by-one hazard is inferred [I] |
| Benchmarking with `timeit` and interpreting results | 7 | 6 | Cell 31 and prompts 1–3 [D] |
| Plotting (title, labeled axes, legend, overlaid series) | 7 | 2 | Cell 30 lists all the criteria (25 pts) [D] |
| Narrative technical writing ("complete sentences, grammatically correct") | 8 | 3 | Cell 30 [D] |
| Recurrences / Master Theorem | 9 | 7 | Syllabus Section 2 and course description [D]. Not in the samples, so it is likely its own assignment [I] |
| Loop invariants / correctness proofs | 8 | 7 | Course description "correctness proofs" [D]. CLRS Ch 2 [I] |
| Graph algorithms (BFS, DFS, Dijkstra, MST) | 9 | 7 | Syllabus Section 4 [D]. Format of the assignments is inferred [I] |
| Tree algorithms (BST, heaps, balanced trees) | 7 | 6 | Syllabus Section 3 [D] |
| DP / greedy design | 7 | 8 | Syllabus Section 5, "as needed" [D] |
| Lower bound (comparison sort Ω(n lg n)) | 6 | 6 | Course description [D]. It motivates radix sort's O(n) [D cell 0 + I] |

### 2.3 What students are expected to already know vs. learn

- **Assumed (not taught):**
  - induction mechanics
  - Python fluency
  - reading type hints
  - how to make a plot
  - how to write a paragraph
- **Learned in the course:**
  - the formal O/Θ/Ω definitions and how to prove them
  - cost models
  - recurrences
  - linear-time sorting
  - the stability/radix connection
  - graph, tree and DP techniques
  - benchmarking interpretation

### 2.4 Hardest parts, and where points disappear

**A1a (proofs)**

1. **Q1: getting the base case right.** n² ≥ 2n + 1 is **false at n = 1 (1 ≥ 3) and n = 2 (4 ≥ 5)**, which is why it starts at 3. Students who "check n = 1" lose points. In the inductive step, you must actually use the hypothesis k² ≥ 2k + 1 *and* the fact k ≥ 3.
2. **Q3.3: induction inside a big-O proof.**
   - The usual mistake is to start from the goal 7(k+1)+8 ≤ c(k+1) and manipulate it until you reach something true. That is backward reasoning and does not prove anything.
   - Instead, start from the left-hand side, apply the hypothesis, and end at the right-hand side.
   - Your choice of c and n₀ must actually make the induction step close.
3. **Q3.4: Θ for different log bases.**
   - Θ means you must show **both** an upper and a lower bound, so you need two constants.
   - You must also say *why* a, b > 1 is required: base 1 is undefined, and a base below 1 makes the log negative.
   - Many students prove only O.
4. **Insertion sort cₜ:** the answer must be written **in terms of the cᵢs** [D]. You must justify dropping the subtracted term (all cᵢ > 0, so subtracting makes T(n) smaller). You must also state n₀.
5. **Generic deductions:**
   - giving c without n₀
   - "proof by examples" (plugging in n = 10, 100)
   - treating "= O(n)" as algebraic equality
   - not stating the definition you are using

**Notebook (code)**

1. **`csortc` stability.**
   - The placement loop must scan the input from right to left, together with prefix sums. Otherwise radix sort breaks in ways that look random.
   - The output must be the **whole values**, not the column digits. The notebook warns about exactly this [D: cell 22].
2. **Radix sort column order:** go from column 0 (least significant) up to `col-1`. Going from most significant to least, or getting the range off by one, fails at higher k.
3. **Weak test oracle (verified by running it).** `checksort` only checks that adjacent elements are in order. It **does not check that the output is a permutation of the input**:

   ```
   checksort([3,1,2], lambda v: [], ...)        -> True
   checksort([3,1,2], lambda v: [0]*len(v), ...) -> True
   ```

   A broken `csort` can pass every provided test. In addition, the radix sort comparer is built on `column`, which is your own code, so a bug in `column` can hide itself.
   - **Fix:** test `result == sorted(original)` and use edge cases: empty list, one element, all duplicates, already sorted, reverse sorted, value k−1, value 0.
4. **The instructor's own bug:** the cell commented "Check the implementation of insertion sort" calls `mergesort` [D: cell 15]. Insertion sort is never tested. If you notice this and fix it in your own tests, it is a cheap way to show the "well tested" quality.
5. **Mutating the input:**
   - `insertionsort` sorts in place.
   - `checksort` passes the original list to the sorter.
   - If your sort mutates its input, later checks run on already-sorted data. Return a new list unless you mean not to.
6. **The benchmark is biased (verified by running it).**
   - In `timeit(stmt, setup, number=8)`, setup runs once and the statement runs 8 times on the **same list**.
   - `insertionsort` sorts in place, so runs 2–8 get already-sorted input, which is the O(n) best case.
   - Measured at n = 3000: **first run 0.126 s, the next 7 runs 0.0015 s in total.**
   - So the insertion sort curve will look much better than O(n²). This is very likely the intended answer to prompt 2 ("counterintuitively perform better"), or at least the best one.
   - Students who blame "small n" or "cache" without noticing this miss the main point. Prove it by re-running with `setup` that copies the list each time, or with `number=1, repeat=8`.
7. **Easy points that get lost:**
   - plot with no title or legend, or axes labeled "x" and "y"
   - separate plots instead of overlaid series
   - answers in bullet fragments instead of complete sentences [D: cell 30]

### 2.5 Most important concepts (ranked)

1. Formal asymptotic definitions and proofs
2. Induction
3. Recurrences (inferred, upcoming)
4. Stability and linear-time sorting
5. Graph algorithms
6. Writing and testing as graded deliverables

---

## Step 3: Preparation Plans

### Plan A: Minimum (1 weekend, about 14 hours)

**Saturday: proofs (7 h)**

| Time | Task |
|---|---|
| 1.5 h | Read CLRS 4e Ch 3 (O, Ω, Θ, the formal definitions). Write the three definitions on an index card. |
| 2 h | Do 12 c/n₀ proofs (Quiz Q1–Q6 plus your own variations). For every one, write "Choose c = __, n₀ = __. For all n ≥ n₀: …". |
| 2 h | Do 6 induction proofs on inequalities (2ⁿ ≥ n², n! ≥ 2ⁿ, …). Use a template: **P(n)**, **Base**, **IH**, **Step (mark where the IH is used)**. |
| 1.5 h | Log rules and Θ(logₐ n) = Θ(log_b n) style problems. Read CLRS §2.2 (the insertion sort cost table). |

**Sunday: code (7 h)**

| Time | Task |
|---|---|
| 2 h | Read CLRS §8.2–8.3 (counting sort, radix sort). Trace counting sort by hand on 8 values with a duplicate, and check that it is stable. |
| 3 h | Practice notebook Tasks 1–3 (digits, stable key-sort, strong checker). |
| 2 h | Practice notebook Task 6: a fair benchmark plus a matplotlib plot with title, axes and legend. Write 3 paragraphs of interpretation. |

**Skip:** graphs, DP, trees. You will learn them in time during the term.

### Plan B: Recommended (2–4 weeks, about 6–8 h per week)

| Week | Focus | Output |
|---|---|---|
| 1 | **Math base:** CLRS Ch 1–3, App. A (summations). Induction (weak and strong). Logs. | 25 proofs written neatly. A one-page "proof templates" sheet. |
| 2 | **Sorting and recurrences:** insertion, merge, heap, quick, counting, radix, bucket (CLRS 2, 6, 7, 8). Recurrences: substitution, recursion tree, Master Theorem (Ch 4). Loop invariants. | All practice notebook tasks. 10 recurrences solved. 1 loop invariant proof per sort. |
| 3 | **Trees and graphs:** BST, heaps, BFS, DFS, topological sort, Dijkstra, Bellman-Ford, Prim, Kruskal (CLRS 12, 20–22). | Hand traces of each algorithm on one 6-node graph. Implement BFS, DFS and Dijkstra with tests. |
| 4 | **DP/greedy intro and test prep:** rod cutting, LCS, activity selection (CLRS 14–15). Build the **open-book index**. | A 2–3 page tabbed index: definitions, Master Theorem cases, algorithm table (time, space, stable?, in-place?), proof templates. |

### Plan C: Competitive (1–2 months, about 8–10 h per week)

Spring 2027 probably starts mid-January, about 7 weeks from now [I], so this plan fits.

1. **Weeks 1–4:** all of Plan B, plus do CLRS end-of-section exercises (not just reading) for Ch 2, 3, 4 and 8.
2. **Week 5: lower bounds and amortized analysis.** Decision-tree Ω(n lg n) proof. Aggregate, accounting and potential methods (CLRS 8.1, 16).
3. **Week 6: design practice (this is for the 15% project).**
   - Take 6 unfamiliar problems (MIT 6.006 / 6.046 OCW problem sets are free).
   - For each one, write: problem restatement, algorithm in pseudocode, correctness argument, time and space analysis, alternatives considered.
   - That is the project format the syllabus implies: "given a computational problem… design and analyze" [D: Syllabus p.5].
4. **Week 7: build a personal algorithms library.** Every algorithm should be in clean Python, with type hints, docstrings and `sorted()`/brute-force oracle tests, plus one shared benchmarking and plotting harness. This lets each future notebook start from tested building blocks. (Cite your own prior code if you reuse it.)
5. **Throughout:** attend Algorithm Addenda in week 1 and ask what format the project takes. He openly invites contact [D].

---

## Step 4: Practice Work

The practice notebook is at **[practice/algorithms_practice.ipynb](practice/algorithms_practice.ipynb)**. It contains coding tasks with built-in tests and no solutions.

### 4.1 Coding exercises (these are in the notebook too)

1. `digits(value, base) -> list[int]`: the base-b digits of a value, least significant first. Use only `//` and `%`.
2. `stable_key_sort(records, key, k)`: sort `(name, score)` tuples by an integer key in [0, k) in O(n + k), **preserving the original order of ties**.
3. `is_sorted_permutation(original, result)`: a test oracle that rejects `[]`, rejects `[0]*n`, and accepts only true sorted permutations.
4. `bucket_sort(floats)` for values in [0, 1). Then measure what happens with skewed (non-uniform) input.
5. `lsd_string_sort(words, width)`: sort fixed-length lowercase strings using stable per-character passes (the same idea as radix sort, in a different domain).
6. `fair_benchmark(sorters, sizes, trials)`: a fresh copy of the input every trial. Show the in-place bias in the provided harness.
7. `count_merge_ops(n)`: instrument merge sort to count comparisons, then plot them against n lg n.
8. `check_bigO(f, g, c, n0, N)`: numeric sanity check of f(n) ≤ c·g(n) for n0 ≤ n ≤ N. This is a debugging aid, **not a proof**.

### 4.2 Quiz questions (answers at the end)

1. Prove 5n² + 3n + 7 = O(n²). Give c and n₀.
2. Is 2ⁿ⁺¹ = O(2ⁿ)? Is 2²ⁿ = O(2ⁿ)? Justify both.
3. Prove n lg n = Ω(n).
4. True or false: if f = O(g), then g = Ω(f).
5. Prove by induction: Σᵢ₌₁ⁿ i = n(n+1)/2.
6. Prove by induction: 2ⁿ ≥ n² for all n ≥ 4. Why not n ≥ 3?
7. Show lg(n!) = Θ(n lg n) (hint: n! ≤ nⁿ and n! ≥ (n/2)^(n/2)).
8. Solve with the Master Theorem: T(n) = 2T(n/2) + n; T(n) = 8T(n/2) + n²; T(n) = T(n/2) + 1.
9. Why does LSD radix sort require a **stable** per-digit sort? Give a 3-element counterexample using an unstable one.
10. Counting sort runs in Θ(n + k). When is it worse than merge sort?
11. Radix sort on n numbers with d digits in base b costs Θ(d(n + b)). For n 32-bit ints, which b minimizes cost, and what does it become?
12. What is the space complexity of counting sort? Is it in-place?
13. Insertion sort's best case is Θ(n). What input gives it, and why?
14. A cost function is T(n) = an + b with a, b > 0. Give c and n₀ showing T(n) = O(n).
15. Why is the base of a logarithm irrelevant inside Θ(·)?
16. What does a comparison-sort decision tree with n! leaves tell you about its height?
17. State the three parts of a loop invariant proof.
18. Write the loop invariant for insertion sort's outer loop.
19. A sorting function passes a checker that only verifies `result[i-1] <= result[i]`. Name two bugs it would miss.
20. In a `timeit` call, why does an in-place sort benchmarked with `number=8` on one setup list give misleading results?

### 4.3 Mini-projects

1. **"Where does the crossover happen?"** Hybrid merge sort that switches to insertion sort below a threshold t. Measure the best t empirically for random, sorted and reverse inputs. Write a one-page report with a plot. (Skills: constants vs. asymptotics, benchmarking, writing.)
2. **Radix sort base tuning.** Sort 10⁵ random 32-bit integers with radix sort in bases 2, 16, 256 and 65536. Plot time against base and explain the result using Θ(d(n + b)).
3. **Proof portfolio.** Typeset (LaTeX or Jupyter Markdown) 10 polished proofs: 4 big-O, 3 induction, 2 Θ, 1 loop invariant. Ask a classmate to try to find a gap in each one.
4. **Graph toolkit preview.** Implement BFS, DFS and Dijkstra on an adjacency list, test them against brute force on random small graphs, and benchmark Dijkstra with a list against `heapq`. (This previews Section 4.)

### 4.4 Notebook-based tasks

All 8 notebook tasks have stubs, hints and assert-based tests. Workflow: implement, run the tests, then do the "reflection" cell. Reflection prompts are written in the instructor's style: full sentences, interpretation of plots.

---

## Step 5: Hidden Curriculum (ranked by impact on your grade)

| Rank | Hidden skill | Why it matters | Evidence |
|---|---|---|---|
| 1 | **Writing proofs that are rigorous and readable** | About 40% of assignments plus most test questions. Graded on process. | A1a grading statement [D]. Answer boxes "are not limits" [D] |
| 2 | **Writing your own test oracles and edge cases** | 50 pts per notebook, and the provided checker is weak | Rubric [D]. `checksort` hole (verified) |
| 3 | **Translating CLRS pseudocode to Python** | CLRS uses 1-indexed arrays and inclusive loops, so off-by-one errors are the most common bug | CLRS textbook [D] + Python notebook [D] → [I] |
| 4 | **Python 3.12 fluency:** type hints, comprehensions, closures, f-strings | The notebook uses all of these without explanation. Python older than 3.12 crashes on cell 5 | Cells 5, 7, 21, 29 [D] |
| 5 | **Experimental methodology:** fresh inputs, repeats, noticing artifacts | Prompts 1–3 reward spotting why measurements differ from theory | Cell 30–31 [D]; bias verified |
| 6 | **Technical writing** (complete, grammatical narrative) | 25 pts per notebook. Also needed for the project. | Cell 30 [D] |
| 7 | **Jupyter/Colab kernel discipline** (run in order, restart and run all before submitting) | The `timeit` call uses `globals()`, so stale function definitions silently change results | Cell 31 [D] → [I] |
| 8 | **Plotting** (matplotlib or Excel) | 25 pts per notebook, and it is easy | Cell 30 [D] |
| 9 | **Typesetting math** (LaTeX/Overleaf or Markdown math) | Neat proofs read as more rigorous. A1a itself is LaTeX. | A1a format [D] → [I] |
| 10 | **Citation discipline, including AI use** | Uncited AI use counts as an academic integrity violation, and you may be questioned orally | Syllabus p.7–8 [D] |

**Low priority for this course (do not spend prep time here):** NumPy, Pandas, ML workflows, Git, Linux, reading research papers. None of them appear in any source [D, by absence]. If you used NumPy in the notebook, you would hide the very operation costs the course asks you to reason about. [I]

---

## Final Deliverable

### A. Top 10 things to learn before the semester starts

1. The formal definitions of O, Ω and Θ, and the "choose c, n₀, verify" proof pattern.
2. Induction on inequalities, written with an explicit "IH used here".
3. Logarithm and exponent algebra (change of base, lg xᵃ, lg(n!)).
4. Summations (arithmetic, geometric) and turning loops into sums.
5. The Master Theorem and recursion trees.
6. Counting sort and **why stability matters**, then LSD radix sort.
7. Writing test oracles against `sorted()` and brute force, plus edge-case lists.
8. A fair `timeit` benchmark plus a properly labeled matplotlib plot.
9. Loop invariants (initialization, maintenance, termination).
10. BFS, DFS and Dijkstra traces by hand.

### B. Topics likely to consume the most student time

1. **Notebook assignments.** Debugging the stable subroutine, then benchmarking, plotting and writing. These take about twice as long as students expect. [I]
2. **Recurrences**, especially recursion trees and cases that do not fit the Master Theorem. [I]
3. **DP problems**, if they are covered (designing the subproblem is the hard part). [I]
4. **The final project write-up.** [I]
5. **Induction proofs** for students without a discrete math background. [I]

### C. Topics likely to be tested (open book, so expect application, not recall)

- Prove f(n) = O/Ω/Θ(g(n)) with constants. [D-adjacent: A1a style] [I]
- Solve recurrences, and analyze the running time of a given pseudocode fragment. [I]
- Trace an algorithm on a given input: counting sort array states, a heap, BFS/DFS order, Dijkstra distances. [I]
- Short "why" questions: stability, lower bound, when linear sort is applicable, best/worst-case inputs. [I]
- Design-and-analyze a small problem (on the 2/3 test and the final). [S]

### D. Predicted future assignment types

| Type | Confidence |
|---|---|
| Proof sets on asymptotics, induction and recurrences (like A1a; "1a" suggests a "1b" exists) | [D] format, [I] for the rest |
| Implement, test, benchmark, write-up notebooks (like Count On It), e.g. heapsort vs. quicksort, hashing, BST operations | [I] |
| Graph notebook: implement BFS/DFS/Dijkstra or MST and benchmark them, or apply them to a toy network | [S] |
| DP notebook, e.g. memoized vs. tabulated vs. naive recursion timing | [S] |
| Final project: one problem, a full design + correctness + complexity report, probably with an implementation | [D] description, [S] details |

The incorrect "Friday Aug 8 2026" date (Aug 8, 2026 is a Saturday; Aug 8, 2025 was a Friday) suggests the syllabus was carried over from an earlier year [I]. That makes it likely the assignments are reused or lightly modified. **The examples you have are probably very close to the real thing** [S].

### E. Prioritized roadmap

1. **Now (this weekend):** Plan A, then run the practice notebook Tasks 1–3 and 6.
2. **Next 3 weeks:** Plan B weeks 1–3. Stop and check: can you do Quiz Q1–Q15 cold in 30 minutes? If yes, go on. If not, repeat week 1.
3. **Remaining weeks before the term:** Plan C items 2–4 (lower bounds, design practice, personal library).
4. **Week 1 of the term:**
   - Buy or borrow CLRS 4e.
   - Set up Python 3.12+ and Jupyter.
   - Go to Algorithm Addenda once.
   - Ask whether assignments are typed, what the project looks like, and when the tests are.
5. **During the term:**
   - Take every quiz until you get 100.
   - Start notebooks on the day they come out.
   - Keep adding to your open-book index after every lecture.
   - Cite any AI use.

---

## Answer key (quiz)

1. For n ≥ 1, 3n ≤ 3n² and 7 ≤ 7n², so the expression is ≤ 15n². c = 15, n₀ = 1.
2. Yes: 2ⁿ⁺¹ = 2·2ⁿ, so c = 2. No: 2²ⁿ/2ⁿ = 2ⁿ, which is unbounded, so no constant c works.
3. For n ≥ 2, lg n ≥ 1, so n lg n ≥ n. c = 1, n₀ = 2.
4. True. Swap the inequality: f ≤ cg means g ≥ (1/c)f.
5. Base: n = 1 gives 1 = 1. Step: Σ₁^(k+1) = k(k+1)/2 + (k+1) = (k+1)(k+2)/2.
6. Base n = 4: 16 ≥ 16. Step: 2^(k+1) = 2·2ᵏ ≥ 2k² ≥ (k+1)², which holds when k² ≥ 2k+1, true for k ≥ 3 (that is your A1a-style lemma). n = 3 fails because 8 < 9.
7. lg n! ≤ lg nⁿ = n lg n. lg n! ≥ (n/2) lg(n/2) = Ω(n lg n).
8. Θ(n lg n); Θ(n³); Θ(lg n).
9. Each pass must keep the previous pass's order when digits are equal. Example: input [22, 21, 12]. The ones-digit pass gives [21, 12, 22]. In the tens-digit pass, 21 and 22 tie on "2". A stable pass keeps them as 21, 22 and gives [12, 21, 22]. An unstable pass may swap them and give [12, 22, 21], which is wrong.
10. When k ≫ n lg n, e.g. sorting 10 values in the range [0, 10⁹).
11. In general, d = 32/lg b passes, so the cost is Θ((32/lg b)(n + b)). Picking b close to n balances the two terms. In practice, b = 2¹⁶ (d = 2 passes) gives linear time for large n, while a huge b wastes time and memory on the count array.
12. Θ(n + k) extra space: a count array plus an output array. Not in-place.
13. Already-sorted input. The inner while loop's test fails immediately every time.
14. c = a + b, n₀ = 1 (since b ≤ bn for n ≥ 1).
15. logₐ n = log_b n / log_b a, and 1/log_b a is a positive constant (a, b > 1).
16. Height ≥ lg(n!) = Ω(n lg n).
17. Initialization, maintenance, termination.
18. At the start of each iteration with index j, A[1..j−1] holds the original first j−1 elements, in sorted order (CLRS indexing).
19. It would miss dropped or duplicated elements (for example returning [] or [0]*n), and values changed to other sorted values.
20. The statement repeats on the already-mutated list, so runs 2–8 measure the best case.
