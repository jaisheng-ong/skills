# EECE 4029 Practice Exercises (C on Linux)

Homework-style practice built from the syllabus learning outcomes. Each file is a **stub with TODOs and built-in tests**. No solutions are included, on purpose:

- The course **bans AI on homework and quizzes** [syllabus p.3–4].
- The point is that you can write this code unaided by the start of the semester.

> **Untested here.** These files were written on a machine with no C compiler, so they have not been compiled. Your first `make` in the Linux VM is the real check. If something doesn't compile, fixing it is good practice too. Expected values in the tests (page faults, banker's results) were computed independently in Python.

## Setup (inside your Linux VM, not on the Windows work laptop)

```bash
sudo apt update
sudo apt install build-essential gdb valgrind linux-headers-$(uname -r)
cd practice
make test          # builds 01-09 and runs all tests; every stub prints FAIL at first
```

| Command | What it does |
|---|---|
| `make 04_semaphore && ./04_semaphore` | Build and run one exercise |
| `./02_mini_shell` | Interactive mini shell. `./02_mini_shell --test` runs its tests. |
| `make asan` → `./01_pointers.asan` | Memory errors and leaks (AddressSanitizer + UBSan) |
| `make tsan` → `./04_semaphore.tsan` | Data races (ThreadSanitizer) |
| `gdb ./05_bankers` → `run` → `bt` | Find where a crash happened |

Each test has a 60-second limit in `make test`. **A timeout almost always means a deadlock in your code.** Attach gdb (`gdb -p <pid>`, then `thread apply all bt`) to see where every thread is blocked.

## Order and what each exercise trains

| # | File | Syllabus outcome / topic | Est. hours | Key ideas |
|---|---|---|---|---|
| 01 | `01_pointers.c` | Foundation (C) | 2–4 | Strings, `malloc(sizeof *p)`, linked lists, function pointers |
| 02 | `02_mini_shell.c` | iii, iv: processes, creation and destruction | 2–3 | `fork`/`execvp`/`waitpid`, exit status decoding, no zombies |
| 03 | `03_pipes.c` | IPC (catalog description) | 2–3 | `pipe`, `dup2`, closing unused ends, `sigaction` |
| 04 | `04_semaphore.c` | v, vi: implement a semaphore | 3–5 | Mutex + condition variable, `while` around wait, bounded buffer |
| 05 | `05_bankers.c` | vii, viii: deadlock avoidance | 2–3 | Need matrix, safety algorithm, request + rollback, file parsing |
| 06 | `06_paging.c` | ix–xi: implement a paging algorithm | 2–4 | FIFO/LRU/OPT/Clock, Belady's anomaly, bit-mask address splits |
| 07 | `07_block_char_dma.c` | xii, xiii: DMA, block and character transfers (**simulation**) | 3–4 | `pread`/`pwrite` whole blocks, per-syscall cost, DMA engine thread + completion "interrupt" |
| 08 | `08_fs_inodes.c` | xiv, xv: files, directories, inodes, file descriptors | 2–3 | `stat` vs. `lstat`, hard vs. soft links, `/proc/self/fd`, shared offsets after `fork` |
| 09 | `09_sockets.c` | Networking (catalog description) | 2–3 | `socket`/`bind`/`listen`/`accept`, partial `send`/`recv`, `shutdown` |
| 10 | `10_kmod/echodev.c` | xiii (kernel side), optional | 3–5 | Kbuild, `insmod`/`rmmod`, `dmesg`, `copy_to_user`/`copy_from_user`, misc device |

## 10_kmod: kernel module (optional, VM only)

**Take a VM snapshot before every `insmod`.** A bug in kernel code can freeze or crash the whole VM. The syllabus warns about exactly this [p.3].

```bash
cd 10_kmod
make                         # uses /lib/modules/$(uname -r)/build
sudo insmod echodev.ko
./test_echodev.sh            # chmod +x test_echodev.sh first
sudo rmmod echodev
sudo dmesg | tail
```

Common problems:

| Symptom | Cause / fix |
|---|---|
| `insmod: ERROR: could not insert module: Key was rejected by service` or `Operation not permitted` | **Secure Boot** is blocking unsigned modules. Turn Secure Boot off in the VM's firmware settings (or sign the module). |
| `make: *** /lib/modules/.../build: No such file or directory` | Install `linux-headers-$(uname -r)`. Install it again after every kernel update. |
| VM freezes after `insmod` | Your module crashed the kernel. Restore the snapshot, then read the Oops in `journalctl -k -b -1`. |

## Ground rules that match the course

- Write every line yourself. Use man pages, OSTEP, Beej's guides and the textbook. Don't use AI.
- Compile with zero warnings (`-Wall -Wextra`). Treat each warning as a bug report.
- Check every system call's return value. `perror()` is your friend.
