/* 03_pipes.c - inter-process communication: pipe, dup2, signals.
 *
 * Trains the catalog item "Unix system programming ... inter-process communication".
 * Reading: Silberschatz 3.6-3.8, Beej's Guide to Unix IPC, man 2 pipe / dup2 / sigaction.
 *
 * Build & test:  make 03_pipes && ./03_pipes
 * NOTE: written without a C compiler on the author's machine; first build in your VM is the real check.
 */
#include <errno.h>
#include <signal.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
#include "check.h"

/* ---- Part 1: read a child's output through a pipe ----------------------- */

/* Run cmd (argv-style, NULL-terminated) with its STDOUT connected to a pipe.
 * The parent reads everything from the pipe and counts '\n' characters.
 * Store the count in *lines and return the child's exit status (or -1 on error).
 * Classic bugs to avoid: forgetting to close the unused pipe ends (the parent will
 * never see EOF if it keeps the write end open!), reading only once (read() may
 * return fewer bytes than asked), not reaping the child. */
int count_lines_of(char *const cmd[], long *lines)
{
    /* TODO: pipe(); fork(); child: dup2(write_end, STDOUT_FILENO), close both ends, execvp, _exit(127)
     *       parent: close write end, read() loop until 0, close read end, waitpid */
    (void)cmd;
    *lines = -1;
    return -1;
}

/* ---- Part 2: a two-stage pipeline  left | right ------------------------- */

/* Equivalent of the shell's   left | right .  Return the exit status of `right`.
 * You need two children. Which process must close which descriptors? Draw it first. */
int pipeline2(char *const left[], char *const right[])
{
    /* TODO */
    (void)left; (void)right;
    return -1;
}

/* ---- Part 3: signals ---------------------------------------------------- */

static volatile sig_atomic_t sigint_count = 0;

/* Install a SIGINT handler with sigaction() that increments sigint_count.
 * Return 0 on success, -1 on error. (Why sigaction and not signal()? Why must the
 * counter be volatile sig_atomic_t? Why is printf() unsafe inside the handler?) */
int install_sigint_counter(void)
{
    /* TODO */
    return -1;
}

/* ======================= tests - do not edit below ======================= */

int main(void)
{
    long n = 0;
    char *const c1[] = {"printf", "a\\nb\\nc\\n", NULL};
    int st = count_lines_of(c1, &n);
    CHECK(st == 0 && n == 3, "count_lines_of(printf a\\nb\\nc\\n) == 3");

    char *const c2[] = {"seq", "1", "20000", NULL};        /* > 64 KiB: needs a read loop */
    st = count_lines_of(c2, &n);
    CHECK(st == 0 && n == 20000, "count_lines_of(seq 1 20000) == 20000 (large output)");

    char *const c3[] = {"no_such_program_xyz", NULL};
    st = count_lines_of(c3, &n);
    CHECK(st == 127 && n == 0, "count_lines_of(missing program) -> status 127, 0 lines");

    char *const l[] = {"seq", "1", "50", NULL};
    char *const r_hit[] = {"grep", "-q", "^50$", NULL};
    char *const r_miss[] = {"grep", "-q", "^51$", NULL};
    CHECK(pipeline2(l, r_hit) == 0, "seq 1 50 | grep -q ^50$  -> 0");
    CHECK(pipeline2(l, r_miss) == 1, "seq 1 50 | grep -q ^51$  -> 1");

    char *const big[] = {"seq", "1", "200000", NULL};
    char *const find_last[] = {"grep", "-q", "^200000$", NULL};
    CHECK(pipeline2(big, find_last) == 0, "large pipeline completes (no deadlock on full pipe)");

    errno = 0;
    CHECK(waitpid(-1, NULL, WNOHANG) == -1 && errno == ECHILD, "no zombies left");

    CHECK(install_sigint_counter() == 0, "install_sigint_counter returns 0");
    if (sigint_count == 0) {
        struct sigaction cur;
        sigaction(SIGINT, NULL, &cur);
        if (cur.sa_handler != SIG_DFL) {             /* only raise if a handler is installed */
            raise(SIGINT); raise(SIGINT); raise(SIGINT);
        }
    }
    CHECK(sigint_count == 3, "handler ran once per SIGINT (3)");

    return check_summary("03_pipes");
}
