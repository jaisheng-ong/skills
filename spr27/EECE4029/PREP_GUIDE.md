# EECE/CS 4029 Operating Systems & Systems Programming: Pre-Semester Prep Guide

Source: `EECE4029_Syllabus_2025_Fall_V1.pdf` (Fall 2025, Version 1, instructor John C. Gallagher). There are no sample assignments, so everything about homework content is inferred.

**Evidence tags**

- **[D] Direct.** Stated in the syllabus. Page numbers are given.
- **[I] Inference.** Reasonable, based on the syllabus plus how OS courses are normally run.
- **[S] Speculation.** Confirm it in week 1.

Confidence levels: **High** ≥ 80%, **Med** 50–80%, **Low** < 50%.

> **Caveat:** the syllabus is for **Fall 2025**. The folder name suggests you take the course in **Spring 2027**. The instructor, the homework and even the language could change. Check the new syllabus on day 1 and adjust this guide.

Companion files:
- [READINESS_CHECK.md](READINESS_CHECK.md): take it first, without looking at the answers.
- [READINESS_ANSWERS.md](READINESS_ANSWERS.md)
- [practice/](practice/): 10 homework-style C exercises.

---

## TL;DR (the TA version)

1. **Homework is 50% of your grade, and it is almost certainly C on Linux, possibly inside the kernel.** [D weights, I language, **High**] Your fluency with C pointers and the Linux command line will decide your grade more than anything else.
2. **AI is completely banned on homework and quizzes** [D p.3–4]. You must be able to write and debug C on your own. Students who leaned on Copilot in earlier courses are the ones at risk. Practice now without it.
3. **Quizzes (20%) are a timing trap.** They are 20 minutes long and open book, but "intentionally designed to be difficult… if you have not done the readings" [D p.4]. **Read the chapter before the quiz.** The book only helps if you already know where things are in it.
4. **The final (30%) is closed book, with a fact sheet the instructor provides** [D p.2]. Expect calculations done by hand: scheduling, banker's algorithm, page faults, address translation. Practice them until they are automatic.
5. **An A needs 93%, and the scale has +/- grades** [D p.4]. Example: homework 97 and quizzes 92 give 48.5 + 18.4 = 66.9 points, so you then need **about 87% on the final**. One late homework (a flat 10% penalty) costs about 0.5–1 point of your final grade. Never be late.
6. **The first homework is installing Linux in a virtual machine (VM)** [D p.3]. **Don't use this Windows 11 Enterprise work laptop for it.** IT policy may block virtualization, and the syllabus warns that coursework can corrupt file systems or stop a machine from booting [D p.3]. Use a personal machine.
7. **Assembly / LC-3:** there is no evidence it is needed, so don't study it for this course. Details are in §1.5.

---

## Step 1: Course Requirements

### 1.1 Topics

The catalog description and the 15 learning outcomes [D p.1–2], mapped to Silberschatz (10th ed.) chapters:

| Module | Outcomes | Silberschatz 10e chapters [I] |
|---|---|---|
| OS and hardware interface, OS structure, general-purpose vs. embedded OS | i, ii | 1–2 |
| Processes: concept, states, creation and termination | iii, iv | 3 |
| Threads and CPU scheduling | (not listed, but standard) | 4–5 |
| Synchronization: critical sections, mutual exclusion, semaphores | v, vi | 6–7 |
| Deadlock, livelock, starvation, avoidance | vii, viii | 8 |
| Memory management: paging and segmentation | ix | 9 |
| Virtual memory and page replacement | x, xi | 10 |
| I/O: DMA, block and character devices | xii, xiii | 12 |
| File systems: storage, directories, inodes, file descriptors, fragmentation | xiv, xv | 13–15 |
| IPC and networking (Unix system programming) | catalog description | 3.4–3.8, 19 |

### 1.2 What the learning outcomes really mean

- **"Explain" outcomes** (i–v, vii, ix, x, xiv, xv): tested by quizzes and the final, with definitions, comparisons and traces.
- **"Implement" outcomes** are the homework:
  - vi: implement a semaphore or locking primitive
  - viii: implement deadlock avoidance code
  - xi: implement a simple paging algorithm
  - xii: implement DMA transfers
  - xiii: implement block and character transfers
- "Implement DMA transfers" and "block and character transfers", together with the warning about kernel panics [D p.3], strongly suggest **Linux kernel modules and device drivers** [I, **High**]. A user-space simulation is the other possibility [I, Med].

### 1.3 Grading structure [D p.4–5]

| Component | Weight | Mechanics | What it means for you |
|---|---|---|---|
| Homework | **50%** | Average of all homework. Up to 1 week late = flat −10 points. After that = 0. | Biggest lever. Start early. Never late. |
| Quizzes | 20% | At least 1 per module. 24-hour window. ≤ 20 minutes. Open book and notes. **Lowest 2 dropped**. Missed = 0. | Read before the quiz opens. The 2 drops are your insurance; don't waste them early. |
| Final exam | 30% | Comprehensive. On campus. **Closed book**, but the instructor provides a fact sheet. | Formulas will be given. Practice understanding and calculation. |

Other policies:
- No extensions except documented force majeure [D p.5].
- Quizzes still happen on snow days [D p.7].
- Email must use the subject "EECE 4029: …" and come from your UC address [D p.7].

### 1.4 Tools and software

| Tool | Status |
|---|---|
| Linux in a VM (installing it is homework #1) | [D p.3] |
| Silberschatz, *Operating System Concepts* 10e. **Buy by ISBN-13 978-1-119-32091-3.** The syllabus's ISBN-10 (0470128720) and the year 2009 belong to the 8th edition, so this is a copy-paste error. | [D p.3] |
| os-book.com/OS10 (slides, practice exercises with solutions) | [D p.3] |
| Canvas (main source of information, recorded lectures) and Discord (help, office hours) | [D p.1, 7] |
| gcc, make, gdb, valgrind / sanitizers, man pages, kernel headers (`linux-headers-$(uname -r)`) | [I, High] |
| VM snapshots, plus an off-machine backup | [D p.3, "off site backup"] |

### 1.5 Programming languages

**No language is named in the syllabus** [D, by absence].

| Language | Likelihood | Reasoning |
|---|---|---|
| **C** | **~90%, High** [I] | "Unix system programming… synchronizing, IPC, networking" means the POSIX C API. Kernel panics mean kernel modules, which must be written in C. |
| Bash / shell | ~80% (as a tool) [I] | Building, loading modules, inspecting `/proc` and `dmesg`. |
| Assembly shown in lecture (x86 or ARM: test-and-set, compare-and-swap, context switch) | ~30% [S] | Common in synchronization lectures. You need to be able to read it, not write it. |
| **Graded .asm homework** | ~10% [S] | Nothing in the syllabus points to it. |
| **LC-3 / LC3Tools** | ~5% [S] | Not mentioned anywhere. LC-3 has no memory-management hardware, so it cannot support the virtual-memory outcomes (x, xi). Its normal home is intro computer-organization courses. |
| Python / Java | Low [S] | Possible for simulators, but nothing suggests it. |

**If you already know LC-3, reuse the ideas, not the tool:**

| LC-3 | OS-course equivalent |
|---|---|
| `TRAP` | System call (moving from user mode into the kernel) |
| PSR privilege bit, supervisor stack | User mode vs. kernel mode, kernel stack |
| Interrupt vector table, `RTI` | Interrupt handling, context save and restore |
| KBSR/KBDR polling | Character device I/O, polling vs. interrupts (and then DMA) |

Confirm the homework language and whether any assembly is used in week 1 (Discord is the preferred channel for course questions [D p.1]).

### 1.6 Math requirements [I]

- **Binary and hex, fluently:** convert, split addresses into fields.
- **Powers of two:** KiB, MiB, GiB, and 2¹⁰ = 1024.
- **Bit operations:** `>>`, `&`, masks such as `0xFFF`. Needed for page number and offset.
- **Basic expected value:** effective access time = hit rate × hit cost + miss rate × miss cost.
- **Simple arithmetic under time pressure:** averages for scheduling waiting times, matrix subtraction for banker's (Need = Max − Allocation).
- No calculus or proofs. This course is not math-heavy. **The difficulty is in systems thinking and C.**

### 1.7 Recommended background (implied, not stated)

| Background | Why |
|---|---|
| C programming (pointers, structs, malloc/free, arrays vs. pointers, function pointers) | Every homework [I] |
| Data structures (linked lists, queues, bitmaps, hash tables, trees) | Ready queues, free lists, page tables, directories |
| Computer organization (CPU, registers, interrupts, memory hierarchy, caches, buses) | Outcome i, plus DMA and I/O |
| Linux command line | Homework #1 onward |
| Concurrency basics (what a thread is) | Synchronization modules |

---

## Step 2: Knowledge Dependency Tree

Format: **Prerequisite → Course Topic → Advanced Topic**. Effort means hours of pre-semester study for someone who has taken intro C and data structures.

### Chain A: Hardware/OS interface (outcomes i, ii)
**Computer organization (CPU, registers, interrupts, memory-mapped I/O) → dual mode, system calls, interrupts and traps, OS structures → kernel entry/exit paths, microkernels vs. monolithic kernels**
- *Why it matters:* every later topic (context switch, page fault, DMA completion) is "hardware raises an interrupt, then the kernel handles it".
- *Review:* OSTEP ch. 4–6 (Limited Direct Execution). Silberschatz ch. 1–2. Your LC-3 notes on TRAP and interrupts, if you have them.
- *Effort:* 3–4 h.

### Chain B: Processes (iii, iv)
**C + the process memory layout (stack, heap, text) → process states, the process control block (PCB), `fork`/`exec`/`wait`/`exit`, zombies and orphans → process groups, signals, a shell's job control**
- *Why it matters:* "process creation and destruction" is an explicit outcome. `fork` puzzles show up on quizzes and exams.
- *Review:* OSTEP ch. 5 (Process API, with homework simulators). `man 2 fork`, `man 2 execvp`, `man 2 waitpid`.
- *Effort:* 4–6 h. **Practice:** [02_mini_shell.c](practice/02_mini_shell.c).

### Chain C: Scheduling (not an outcome, but in the textbook)
**Queues + averages → FCFS, SJF, SRTF, Round Robin (RR), priority; Gantt charts; waiting/turnaround/response time → multilevel feedback queues, real-time scheduling (rate-monotonic, earliest-deadline-first), Linux's scheduler (CFS / EEVDF)**
- *Why it matters:* the most predictable calculation on any OS final [I, High].
- *Review:* OSTEP ch. 7–8. Silberschatz ch. 5 practice exercises.
- *Effort:* 3 h.

### Chain D: Threads and synchronization (v, vi)
**Threads and pthreads; what "atomic" means → race conditions, critical sections, mutex, semaphore (wait/signal), condition variables, bounded buffer, readers-writers, dining philosophers → spinlocks in the kernel, atomic instructions (test-and-set, compare-and-swap), lock-free structures, memory ordering**
- *Why it matters:* "implement a semaphore" is an explicit outcome. Concurrency bugs are the biggest time sink in the course [I].
- *Review:* OSTEP ch. 26–31 (the best treatment available, and free). Silberschatz ch. 6–7. `man pthread_mutex_lock`, `man pthread_cond_wait`.
- *Effort:* 8–10 h. **Practice:** [04_semaphore.c](practice/04_semaphore.c).

### Chain E: Deadlock (vii, viii)
**Resource allocation, matrices → the 4 conditions needed for deadlock (Coffman), resource-allocation graphs, prevention / avoidance (banker's) / detection, livelock, starvation → lock ordering in real code, deadlock detection in databases and kernels (lockdep)**
- *Why it matters:* "implement deadlock avoidance code" means banker's algorithm or a lock-ordering discipline [I, High].
- *Review:* Silberschatz ch. 8 (the banker's example). OSTEP ch. 32.
- *Effort:* 3–4 h. **Practice:** [05_bankers.c](practice/05_bankers.c).

### Chain F: Memory and virtual memory (ix, x, xi)
**Pointers, hex, bit masks, powers of two → contiguous allocation (first/best/worst fit), fragmentation, paging, page tables, TLB, effective access time, multi-level tables → demand paging, page replacement (FIFO/OPT/LRU/Clock), Belady's anomaly, thrashing and working sets, copy-on-write, mmap**
- *Why it matters:* "implement a simple paging algorithm" [D]. Address translation and page-fault counting are classic exam problems [I, High].
- *Review:* OSTEP ch. 13–23. Silberschatz ch. 9–10.
- *Effort:* 8–10 h. **Practice:** [06_paging.c](practice/06_paging.c).

### Chain G: I/O and device drivers (xii, xiii)
**Interrupts, memory-mapped I/O, buses → polling vs. interrupts vs. DMA, block vs. character devices, buffering, kernel I/O subsystem → Linux character driver (`file_operations`, `register_chrdev`, `copy_to_user`), the DMA API (`dma_alloc_coherent`), block layer**
- *Why it matters:* most likely the hardest homework, and the source of the kernel panic warning [I, High].
- *Review:* Silberschatz ch. 12. OSTEP ch. 36. *The Linux Kernel Module Programming Guide* (sysprog21, free, kept current for recent kernels).
- *Effort:* 8–12 h. **Practice:** [07_block_char_dma.c](practice/07_block_char_dma.c), [10_kmod/](practice/10_kmod/).

### Chain H: File systems (xiv, xv)
**Trees, linked lists, `open`/`read`/`write`/`close` → files, directories, allocation methods (contiguous/linked/indexed), inodes, the file descriptor table, hard vs. soft links, fragmentation → journaling, log-structured file systems, the VFS layer, crash consistency**
- *Why it matters:* inode and file descriptor concepts appear in outcomes and are easy exam points. The "max file size with inode pointers" calculation is classic [I, High].
- *Review:* OSTEP ch. 39–42. Silberschatz ch. 13–15.
- *Effort:* 4–6 h. **Practice:** [08_fs_inodes.c](practice/08_fs_inodes.c).

### Chain I: IPC and networking (catalog description)
**File descriptors, `fork` → pipes, `dup2`, signals, shared memory, message queues, sockets (TCP client/server) → `select`/`poll`/`epoll`, concurrent servers**
- *Why it matters:* listed in the catalog description [D]. Likely 1–2 homeworks [I, Med].
- *Review:* *Beej's Guide to Network Programming*. *Beej's Guide to Unix IPC*. Silberschatz §3.4–3.8.
- *Effort:* 5–6 h. **Practice:** [03_pipes.c](practice/03_pipes.c), [09_sockets.c](practice/09_sockets.c).

### Foundation that everything depends on
**C fluency + the Linux command line + gdb.** Effort: 6–15 h depending on your starting point. This one item is worth more than the rest of the tree combined.

---

## Step 3: Predicted Instructor Expectations

### 3.1 Likely homework assignments

| Prediction | Confidence | Basis |
|---|---|---|
| HW1: install Linux in a VM, with step-by-step instructions provided | **Certain** | [D p.3] |
| Process programs in C: `fork`/`exec`/`wait`, maybe a mini shell | High | Outcomes iii, iv + "Unix system programming" |
| Implement a semaphore or lock (from pthread primitives or atomics), plus a classic synchronization problem | High | Outcome vi [D] |
| Deadlock avoidance: banker's algorithm or a lock-ordering fix in multithreaded code | High | Outcome viii [D] |
| Page-replacement simulator (FIFO/LRU/OPT/Clock) or address translator | High | Outcome xi [D] |
| **Linux kernel module(s): hello world, then a character device driver** | Med-High | Outcomes xii–xiii + kernel panic warning [D p.3] |
| DMA transfer in a driver, or a simulated DMA | Med | Outcome xii. Real DMA needs hardware, so expect a virtual device or a simulation [S] |
| File system exercises (`stat`/inodes, or a toy file system on a disk image) | Med | Outcomes xiv, xv |
| IPC / sockets program | Med | Catalog description |

### 3.2 Likely projects
- **There is no project in the grade breakdown** [D p.4]. Expect 1–2 **large homeworks** that act like projects (the character driver, a shell, or a simulator) [I, Med]. Plan for 15–25 hours on those.

### 3.3 Likely final exam topics (closed book, fact sheet provided)

| Topic | Confidence |
|---|---|
| CPU scheduling Gantt charts and average waiting/turnaround time | High |
| Page replacement fault counts, including Belady's anomaly | High |
| Address translation (page number/offset, multi-level tables), effective access time with a TLB | High |
| Banker's safety algorithm and request evaluation | High |
| Definitions: process states, critical section requirements (mutual exclusion, progress, bounded waiting), deadlock vs. livelock vs. starvation | High |
| Semaphore code tracing: "what values can the counter have?", "does this deadlock?" | Med-High |
| Inodes: maximum file size, hard vs. soft links, file descriptors after `fork` | Med |
| DMA vs. interrupt-driven vs. programmed I/O tradeoffs; block vs. character devices | Med |
| `fork()` output-counting puzzles | Med |
| Memory allocation (first/best/worst fit), internal vs. external fragmentation | Med |

**Fact-sheet strategy:** the sheet will probably list formulas and API names [S]. It will not give you the *method*. You must practice the procedures until they are automatic.

### 3.4 Skills students commonly lack (the TA's list)
1. **C pointers and memory:** dangling pointers, `malloc(sizeof(ptr))` bugs, off-by-one string termination, not checking return values.
2. **Debugging without AI:** gdb backtraces, `printf` bisection, AddressSanitizer / ThreadSanitizer, reading compiler warnings.
3. **Reading man pages** (section 2 = system calls, 3 = library functions).
4. **Kernel build and debug habits:** matching headers, kbuild Makefiles, `dmesg`, `insmod`/`rmmod`, and **taking a VM snapshot before every `insmod`**.
5. **Thinking about concurrency:** assuming `count++` is atomic, forgetting that `pthread_cond_wait` needs a `while` loop.
6. **Doing the reading before the quiz**, given the 20-minute open-book design.
7. **Time management:** a flat −10 for being up to a week late, and no extensions.

---

## Step 4: Preparation Strategy

### Plan 1: One weekend (about 14 h, highest return)

| Block | Hours | Do this |
|---|---|---|
| Sat AM | 3 | **Set up a Linux VM on a personal machine** (Ubuntu LTS, VirtualBox or VMware; UTM on Apple Silicon). Take a snapshot. Install `build-essential gdb valgrind linux-headers-$(uname -r)`. This is a dry run of HW1. |
| Sat PM | 4 | **C refresher without AI.** Pointers, arrays, structs, malloc/free, function pointers. Do [01_pointers.c](practice/01_pointers.c) until `make test` passes with ASan clean. |
| Sun AM | 3 | **Process API.** Read OSTEP ch. 5. Do [02_mini_shell.c](practice/02_mini_shell.c). |
| Sun PM | 3 | **Threads.** Read OSTEP ch. 26–27. Write a racy counter, see it fail, fix it with a mutex. Start [04_semaphore.c](practice/04_semaphore.c). |
| Sun eve | 1 | Take [READINESS_CHECK.md](READINESS_CHECK.md) and write down your gaps. |

### Plan 2: One month (about 6–8 h/week, realistic)

| Week | Focus | Output |
|---|---|---|
| 1 | Weekend plan + Linux command line (MIT Missing Semester lectures 1–3) | VM, practice 01–02 passing |
| 2 | Synchronization + deadlock (OSTEP 26–32, Silberschatz 6–8) | Practice 04, 05. Readiness problem-solving Q4 and Q5 done by hand. |
| 3 | Memory + virtual memory (OSTEP 13–23) | Practice 06. 10 hand-worked page-fault and address-translation problems. |
| 4 | I/O + file systems + **first kernel module** (sysprog21 guide ch. 1–4) | Practice 07, 08. Build and load a first module in the VM. Retake the readiness check. |

### Plan 3: Two months (about 8–10 h/week, aiming for the top)

Everything in Plan 2, plus:
1. **Week 5: IPC and networking.** Practice 03 and 09. Beej's guides.
2. **Week 6: character device driver.** Practice 10 (`10_kmod/echodev.c`): `/dev` echo device, `copy_to_user`/`copy_from_user`, a mutex inside the driver. Read sysprog21 on character devices and `/proc`.
3. **Week 7: exam drill.** Do every Silberschatz practice exercise for ch. 5, 6, 8, 9, 10 (solutions are on os-book.com). Time yourself.
4. **Week 8 (optional stretch): MIT 6.1810 (formerly 6.S081) xv6 labs** "util" and "syscall". These are the best way to really understand how a kernel works, but they are not required for an A.

During the semester:
- Read each chapter **before** its lecture.
- Take quizzes early in the 24-hour window.
- Start homework the day it is released.
- Snapshot the VM before every kernel experiment.
- Keep a handwritten "methods" sheet to practice from for the final.

---

## Final Deliverable

### A. Top 10 things to learn before class starts
1. **C pointers and dynamic memory**, written and debugged without AI.
2. **The Linux command line:** files, permissions, processes (`ps`, `kill`), `man`, `dmesg`, package install.
3. **VM management:** install, snapshot, restore, shared folders, backups.
4. **`fork`/`exec`/`wait`** and what each process sees.
5. **pthreads, mutexes and condition variables**, and why `count++` is a race.
6. **Semaphores:** semantics, and the bounded-buffer solution.
7. **Banker's safety algorithm**, done by hand and in code.
8. **Paging:** page number/offset bit splits, page tables, TLB and effective access time; FIFO/LRU/OPT/Clock fault counting.
9. **A hello-world Linux kernel module:** build with kbuild, `insmod`, read `dmesg`, `rmmod`.
10. **Debugging tools:** gdb (`run`, `bt`, `break`, `print`), `-fsanitize=address,thread`, valgrind.

### B. Biggest risks for a student entering unprepared
1. **Weak C plus an AI ban.** The homework is 50% and you can't use an assistant. This is the number one cause of failing grades [I].
2. **Wrecking the machine you depend on.** A kernel panic or a corrupted VM disk the night before a deadline, with no snapshot. The syllabus explicitly warns about this [D p.3].
3. **Corporate laptop restrictions.** Virtualization blocked, no admin rights. Find out on a personal machine **before** HW1 is due [I].
4. **Skipping the reading,** so quizzes become impossible in 20 minutes [D p.4].
5. **Underestimating the closed-book final.** With an A at 93%, you can't absorb a weak final [D].
6. **Late homework.** −10 each time, with no extensions [D p.5].
7. **Concurrency bugs that only appear sometimes.** They pass once and fail during grading.

### C. Skills likely assumed but not stated
- C programming at the level of an intermediate course (the syllabus never says "C")
- Linux shell use and editing files (vim, nano or VS Code Remote)
- Using `make`, gcc warnings and gdb
- Reading man pages and kernel documentation
- Binary and hex arithmetic
- Basic computer organization (interrupts, memory hierarchy)
- Backup and snapshot discipline
- Using Discord and Canvas, and writing professional email (subject-line rule) [D p.7]

### D. Prioritized study order
1. Linux VM + command line
2. C pointers and memory
3. Process API
4. Threads + mutex + condition variables
5. Semaphores and classic problems
6. Paging and address translation
7. Page replacement
8. Banker's / deadlock
9. Scheduling calculations
10. Kernel module hello world
11. File systems / inodes
12. IPC / sockets
13. Character driver / DMA concepts
14. Optional: xv6

### E. Recommended resources

| Resource | Cost | Use it for |
|---|---|---|
| **OSTEP**, *Operating Systems: Three Easy Pieces* (ostep.org) | Free | The clearest explanations: processes, concurrency, VM, file systems |
| **Silberschatz 10e** + os-book.com practice exercises | Required | Matches the quizzes, so read the assigned chapters |
| *The Linux Kernel Module Programming Guide* (sysprog21 on GitHub) | Free | Kernel modules, character devices, `/proc` |
| *Beej's Guide to C* / *Network Programming* / *Unix IPC* (beej.us) | Free | C refresher, sockets, pipes, signals |
| MIT **The Missing Semester** (missing.csail.mit.edu) | Free | Shell, editors, debugging, Makefiles |
| *The Linux Command Line*, W. Shotts (linuxcommand.org) | Free | Command line basics |
| K&R, *The C Programming Language* | ~$40 | C reference |
| CS:APP (Bryant & O'Hallaron) ch. 8–9 | Library | Exceptional control flow, virtual memory (optional, deep) |
| MIT 6.1810 xv6 labs | Free | Stretch: real kernel hacking |

**On AI in this course:** using AI to study *before* the course, as with this guide, is not covered by the ban. The ban is on "homework… quizzes or other written assessments" [D p.3–4]. But for the reasons the syllabus gives, write every line of the practice C yourself. The practice files include no solutions on purpose.
