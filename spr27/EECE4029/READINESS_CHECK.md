# EECE 4029 Readiness Check

**Rules:** no book, no internet, no AI, pencil and paper (use a terminal only where a question says so). Allow about 90 minutes.

Mark each question **C** (confident and correct), **U** (unsure) or **N** (no idea). Then check your answers in [READINESS_ANSWERS.md](READINESS_ANSWERS.md).

Every **U** or **N** is a preparation gap. The tag `→ §` points to the dependency chain in [PREP_GUIDE.md](PREP_GUIDE.md) that fixes it.

---

## Part A: Conceptual (10)

1. What is the difference between a **process** and a **thread**? Name two things threads in one process share and two things each thread has privately. `→ Chain B/D`
2. Why does a CPU have **user mode** and **kernel mode**? What happens, step by step, when a program calls `read()`? `→ Chain A`
3. Name the five classic **process states** and one event that causes each transition. `→ Chain B`
4. What is a **zombie** process? What is an **orphan**? Who cleans each one up? `→ Chain B`
5. State the **three requirements** a correct critical-section solution must satisfy. `→ Chain D`
6. Define **deadlock**, **livelock** and **starvation**, and give a one-line real-world example of each. `→ Chain E`
7. List the **four conditions** that must all hold for deadlock. Which one does "always acquire locks in a fixed order" break? `→ Chain E`
8. Why does **virtual memory** exist? Give three distinct benefits. `→ Chain F`
9. Compare **programmed I/O (polling)**, **interrupt-driven I/O** and **DMA**. When is DMA worth its setup cost? `→ Chain G`
10. What is an **inode**? What is **not** stored in it? What is a **file descriptor**, and where does it live? `→ Chain H`

## Part B: Technical, C and Linux (10)

11. What does this print?
    ```c
    int a[] = {10, 20, 30, 40, 50};
    int *p = a;
    p += 2;
    printf("%d %zu\n", *p, sizeof(a) / sizeof(a[0]));
    ```
    `→ Foundation`
12. What is wrong here, and how do you fix it?
    ```c
    char *s = "hello";
    s[0] = 'H';
    ```
13. What is wrong here?
    ```c
    int *make_counter(void) { int c = 0; return &c; }
    ```
14. Find the bug:
    ```c
    struct node { int val; struct node *next; };
    struct node *n = malloc(sizeof(struct node *));
    n->val = 5; n->next = NULL;
    ```
15. How many times is `hi` printed? How many processes run in total for (b)?
    ```c
    /* (a) */ for (int i = 0; i < 3; i++) fork();  printf("hi\n");
    /* (b) */ if (fork() && fork()) fork();       printf("hi\n");
    ```
    `→ Chain B`
16. With 4 KiB pages and 32-bit addresses, write C expressions for the **page number** and the **offset** of `uint32_t va`. What are they for `va = 0x12345678`? `→ Chain F`
17. After `dup2(fd, STDOUT_FILENO);`, where does `printf` output go? Why do shells use this? `→ Chain I`
18. Linux commands: (a) list all your processes with their PIDs; (b) end PID 4242 gracefully, then forcefully; (c) show the last kernel log messages; (d) list the open file descriptors of PID 4242; (e) what does `chmod 750 f` allow? `→ Foundation`
19. In a Makefile, what do `$@` and `$<` mean? Why might a rule fail with "missing separator"? `→ Foundation`
20. Your program segfaults. Give the exact gcc flags and gdb commands to find the line where it crashed. Which sanitizer flag catches a data race? `→ Foundation`

## Part C: Problem solving (10)

21. **Scheduling.** Processes arrive as follows (ms):

    | Proc | Arrival | Burst |
    |---|---|---|
    | P1 | 0 | 8 |
    | P2 | 1 | 4 |
    | P3 | 2 | 9 |
    | P4 | 3 | 5 |

    Draw Gantt charts and compute the **average waiting time** for (a) FCFS, (b) non-preemptive SJF, (c) SRTF (preemptive SJF), (d) Round Robin with quantum 4. In (d), a newly arrived process joins the queue *before* the process that was just preempted. `→ Chain C`
22. **Banker's algorithm.** Five processes, resources A, B, C. Available = (3, 3, 2).

    | | Allocation (A B C) | Max (A B C) |
    |---|---|---|
    | P0 | 0 1 0 | 7 5 3 |
    | P1 | 2 0 0 | 3 2 2 |
    | P2 | 3 0 2 | 9 0 2 |
    | P3 | 2 1 1 | 2 2 2 |
    | P4 | 0 0 2 | 4 3 3 |

    (a) Compute Need. (b) Is the state safe? Give a safe sequence. (c) P1 requests (1, 0, 2): grant it? (d) After granting (c), P4 requests (3, 3, 0): grant? (e) Also after (c), P0 requests (0, 2, 0): grant? `→ Chain E`
23. **Page replacement.** Reference string `7 0 1 2 0 3 0 4 2 3 0 3 2 1 2 0 1 7 0 1`, with 3 frames, initially empty. Count the page faults for FIFO, LRU, OPT and Clock (second chance; the hand advances after each placement). `→ Chain F`
24. **Belady's anomaly.** For `1 2 3 4 1 2 5 1 2 3 4 5`, count FIFO faults with 3 frames and with 4 frames. What is surprising? `→ Chain F`
25. **Two-level paging.** A 32-bit address is split 10 / 10 / 12 (outer index / inner index / offset). Give the three fields for `0x00403ABC`. How large is a *single-level* page table for this address space with 4-byte entries? `→ Chain F`
26. **Effective access time.** Memory access = 100 ns; ignore TLB lookup time. A TLB miss costs one extra memory access. What is the EAT for TLB hit ratios of 80% and 99%? `→ Chain F`
27. **Race trace.** Two threads each run `for (i = 0; i < 1000; i++) count++;` on a shared `int count = 0` with no lock. What final values are possible? Why isn't the answer always 2000? `→ Chain D`
28. **Semaphores.** Using semaphores `empty`, `full` and `mutex`, write pseudocode for the producer and consumer of a bounded buffer of size N. Give the initial values. What goes wrong if the producer does `wait(mutex)` *before* `wait(empty)`? `→ Chain D`
29. **Inodes.** Blocks are 4 KiB and block pointers are 4 bytes. An inode has 12 direct pointers, 1 single-indirect, 1 double-indirect and 1 triple-indirect. What is the maximum file size? `→ Chain H`
30. **Allocation.** Memory partitions (in order) are 300, 600, 350, 200, 750, 125 KB. Processes of 115, 500, 358, 200, 375 KB arrive in that order. Place them using first-fit, best-fit and worst-fit (holes shrink after each placement). Which strategy fails to place a process? `→ Chain F`

---

### Scoring

| C count | Meaning |
|---|---|
| 27–30 | Ready. Use the 2-month plan to aim for the top. |
| 20–26 | Normal. Follow the 1-month plan and focus on your U/N chains. |
| 12–19 | Real gaps. Do the 1-month plan in full. Make C fluency (Q11–Q20) the priority. |
| < 12 | Start with the Foundation (C + Linux) before any OS theory. |

Weight Part B most heavily. Gaps there hurt the homework (50% of the grade). Part C gaps hurt the final (30%), but drilling fixes them quickly.
