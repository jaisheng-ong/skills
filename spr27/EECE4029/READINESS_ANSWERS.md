# EECE 4029 Readiness Check: Answer Key

Take [READINESS_CHECK.md](READINESS_CHECK.md) first. All numeric answers were computed with a script before being written here.

---

## Part A: Conceptual

1. **Process vs. thread.**
   - A process is a running program with its own address space and resources.
   - A thread is a unit of execution inside a process.
   - Threads in one process **share** the code, heap, global data and open file descriptors.
   - Each thread has its **own** stack, registers and program counter (plus its own thread-local storage).
2. **User and kernel mode.** The two modes protect the OS and other processes from buggy or malicious code, because privileged instructions and devices are only usable in kernel mode. The path of `read()`:
   1. The library wrapper puts the syscall number and arguments in registers.
   2. A trap instruction (`syscall`/`svc`) switches the CPU to kernel mode and jumps to the trap handler.
   3. The kernel validates the arguments and performs the I/O, possibly blocking the process.
   4. The kernel copies the data to the user buffer.
   5. It returns to user mode with the result.
3. **Process states:**
   - **New → Ready:** admitted.
   - **Ready → Running:** dispatched by the scheduler.
   - **Running → Ready:** timer interrupt or preemption.
   - **Running → Waiting:** I/O or event wait.
   - **Waiting → Ready:** I/O done.
   - **Running → Terminated:** `exit`.
4. **Zombie:** a child that has exited but whose parent hasn't called `wait()` yet. Its process-table entry remains. The parent reaps it with `wait`. **Orphan:** a child whose parent has died. It is re-parented to `init`/`systemd` (PID 1, or a subreaper), which reaps it.
5. **Critical-section requirements:**
   - **Mutual exclusion:** only one process in the critical section at a time.
   - **Progress:** if the critical section is free, the choice of who enters next can't be postponed indefinitely.
   - **Bounded waiting:** there is a limit on how many times others can enter before a waiting process gets in.
6. **Deadlock, livelock, starvation:**
   - **Deadlock:** a set of processes each waiting for a resource held by another, so nobody proceeds. *Two cars at a one-lane bridge, each waiting for the other.*
   - **Livelock:** processes keep changing state in response to each other but make no progress. *Two people in a hallway who keep stepping aside the same way.*
   - **Starvation:** one process waits indefinitely while others proceed. *A low-priority job never scheduled.*
7. **Deadlock conditions:** mutual exclusion, hold and wait, no preemption, circular wait. A fixed lock order breaks **circular wait**.
8. **Why virtual memory:**
   - isolation and protection between processes
   - programs larger than physical memory (demand paging)
   - simple linking and loading (each process sees the same layout)
   - efficient sharing (shared libraries, copy-on-write `fork`)
   - no external fragmentation of physical memory (paging)
9. **I/O methods:**
   - **Polling:** the CPU busy-checks a status register, wasting CPU cycles.
   - **Interrupt-driven:** the device interrupts the CPU for each unit (byte or word).
   - **DMA:** a DMA controller moves a whole block between the device and memory, then interrupts once.

   DMA is worth its setup cost for **large block transfers** (disk, network). For tiny or rare transfers, the setup overhead dominates.
10. **Inodes and file descriptors.**
    - An **inode** holds file metadata: type, permissions, owner, size, timestamps, link count and block pointers.
    - It does **not** store the file's **name**. Names live in directory entries, which map name → inode number. That is why hard links work.
    - A **file descriptor** is a small integer indexing the **per-process open-file table**, which points into the system-wide open-file table (file offset, mode), which points to the inode.

## Part B: Technical

11. `30 5`. `p` points to `a[2]`. `sizeof(a)/sizeof(a[0])` is the element count. This only works on a real array, not on a pointer.
12. The string literal lives in read-only memory, so modifying it is **undefined behaviour** and usually a segfault. Fix: `char s[] = "hello";` (a writable array copy).
13. It returns the address of a local variable. `c` dies when the function returns, so the pointer **dangles**. Fix: `malloc` it (and free it later), use `static`, or have the caller pass a pointer in.
14. It allocates the size of a **pointer** (8 bytes), not the struct (16 bytes with padding), which is a heap overflow. Fix: `malloc(sizeof(struct node))` or the idiom `malloc(sizeof *n)`. Also check for `NULL`.
15. (a) **8** (2³ processes). (b) **4 processes**, so `hi` prints 4 times.
    - The first `fork`'s child gets 0, the `&&` short-circuits, and it prints.
    - The parent does the second `fork`. That child gets 0, the condition is false, and it prints.
    - The parent's condition is true, so it does the third `fork`. Both parent and that child print.
16. `va >> 12` and `va & 0xFFF`. For `0x12345678`: page number = **0x12345**, offset = **0x678**.
17. To whatever `fd` refers to (a file, a pipe, a socket). Descriptor 1 now points to the same open file. Shells use this for redirection (`>`) and pipes (`|`): fork, `dup2` in the child, then `exec`.
18. Commands:
    - (a) `ps -u $USER` (or `ps aux`, or `top`/`htop`)
    - (b) `kill 4242` (SIGTERM), then `kill -9 4242` (SIGKILL)
    - (c) `dmesg | tail` (or `sudo dmesg -w`, or `journalctl -k`)
    - (d) `ls -l /proc/4242/fd` (or `lsof -p 4242`)
    - (e) owner rwx, group r-x, others nothing
19. `$@` is the target name. `$<` is the first prerequisite. "Missing separator" means the recipe line is indented with **spaces instead of a TAB**.
20. Steps:
    1. Compile with `gcc -g -O0 -Wall -Wextra prog.c -o prog`.
    2. Run `gdb ./prog`, then `run`. After the crash, `bt` shows the backtrace, `frame N` selects a frame, and `print var` shows values.
    3. Alternatively, `-fsanitize=address` gives the line directly.
    4. Data races: `-fsanitize=thread` (don't combine it with ASan).

## Part C: Problem solving

21. **Scheduling** (W = waiting time = finish − arrival − burst).

    | Algorithm | Gantt chart | W(P1, P2, P3, P4) | **Average W** |
    |---|---|---|---|
    | FCFS | P1 0–8, P2 8–12, P3 12–21, P4 21–26 | 0, 7, 10, 18 | **8.75 ms** |
    | SJF (non-preemptive) | P1 0–8, P2 8–12, P4 12–17, P3 17–26 | 0, 7, 15, 9 | **7.75 ms** |
    | SRTF | P1 0–1, P2 1–5, P4 5–10, P1 10–17, P3 17–26 | 9, 0, 15, 2 | **6.5 ms** |
    | RR (q = 4) | P1 0–4, P2 4–8, P3 8–12, P4 12–16, P1 16–20, P3 20–24, P4 24–25, P3 25–26 | 12, 3, 15, 17 | **11.75 ms** |

    Lesson: SRTF minimizes average waiting time, while RR trades waiting time for response time.

22. **Banker's algorithm.**
    - (a) **Need = Max − Allocation:**
      - P0 = (7, 4, 3)
      - P1 = (1, 2, 2)
      - P2 = (6, 0, 0)
      - P3 = (0, 1, 1)
      - P4 = (4, 3, 1)
    - (b) **Safe.** One safe sequence is ⟨P1, P3, P4, P0, P2⟩. The textbook gives ⟨P1, P3, P4, P2, P0⟩, and both are valid. Any order where each Need ≤ Work at that step counts.
    - (c) The request (1, 0, 2) ≤ Need₁ (1, 2, 2) and ≤ Available (3, 3, 2). Pretend to allocate: Available becomes (2, 3, 0). Run the safety check again: still safe (⟨P1, P3, P4, P0, P2⟩). **Grant.**
    - (d) (3, 3, 0) > Available (2, 3, 0), so the resources are not available. **P4 must wait.**
    - (e) (0, 2, 0) ≤ Available (2, 3, 0), but pretending to allocate leaves Available = (2, 1, 0), and then **no process's Need fits**. The state is unsafe, so **deny (P0 waits)**.
23. **Page replacement, 3 frames:** **FIFO 15, LRU 12, OPT 9, Clock 14.** (For reference, with 4 frames: FIFO 10, LRU 8, OPT 8, Clock 9.)
24. **Belady's anomaly:** FIFO gives **9 faults with 3 frames and 10 with 4.** Adding memory *increased* the faults. That is Belady's anomaly. Stack algorithms such as LRU and OPT never show it.
25. **Two-level paging:** outer = **1**, inner = **3**, offset = **0xABC**. A single-level table has 2²⁰ entries × 4 B = **4 MiB per process**, which is why multi-level tables exist.
26. **Effective access time:** EAT = h·100 + (1−h)·200. That gives **120 ns** at 80% and **101 ns** at 99%.
27. Any value from **2 to 2000** is possible. The answer usually falls well below 2000 on a multicore machine.
    - `count++` is really three steps: load, add, store. If the threads interleave between the load and the store, one update overwrites the other.
    - The minimum of 2 needs an adversarial interleaving. You don't need to know that for most exams, but knowing "not atomic: lost updates" is essential.
28. **Bounded buffer.** Initial values: `empty = N`, `full = 0`, `mutex = 1`.
    ```
    producer:                    consumer:
      wait(empty)                  wait(full)
      wait(mutex)                  wait(mutex)
      insert item                  remove item
      signal(mutex)                signal(mutex)
      signal(full)                 signal(empty)
    ```
    If the producer takes `mutex` first and the buffer is full, it blocks on `empty` **while holding mutex**. The consumer then can't get `mutex` to free a slot, so the two **deadlock**.
29. **Inode maximum file size:** 4096 / 4 = 1024 pointers per block.
    - 12 × 4 KiB = 48 KiB
    - 1024 × 4 KiB = 4 MiB
    - 1024² × 4 KiB = 4 GiB
    - 1024³ × 4 KiB = 4 TiB

    Total: 48 KiB + 4 MiB + 4 GiB + 4 TiB ≈ **4.004 TiB** (4,402,345,721,856 bytes).
30. **Allocation:**
    - **First-fit:** 115 → 300; 500 → 600; 358 → 750; 200 → 350; 375 → the 392 KB left in the 750 partition. All placed.
    - **Best-fit:** 115 → 125; 500 → 600; 358 → 750; 200 → 200; 375 → the 392 left from the 750. All placed.
    - **Worst-fit:** 115 → 750; 500 → the 635 left from the 750; 358 → 600; 200 → 350; **375 fails.** The largest remaining hole is 300.

    Worst-fit fails here.
