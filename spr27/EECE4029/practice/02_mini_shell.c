/* 02_mini_shell.c - process creation and destruction: fork / execvp / waitpid.
 *
 * Trains syllabus outcomes iii ("process", "process state") and iv (process creation
 * and destruction). Reading: OSTEP ch. 5, Silberschatz ch. 3, man 2 fork / execvp / waitpid.
 *
 * Usage:
 *   ./02_mini_shell           interactive:  mysh> ls -l /tmp
 *   ./02_mini_shell --test    run the tests
 *
 * No quoting, pipes or redirection - just words separated by spaces/tabs.
 * Built-ins: "exit" (leave the shell) and "cd DIR" (why must cd be a built-in? answer in a comment!).
 *
 * NOTE: written without a C compiler on the author's machine; first build in your VM is the real check.
 */
#include <errno.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
#include "check.h"

#define MAX_ARGS 64

/* Split `line` IN PLACE into words separated by spaces, tabs or a trailing newline.
 * Fill argv[0..n-1] with pointers into `line`, set argv[n] = NULL, return n.
 * At most max_args-1 words are stored (leave room for the NULL).
 * Hint: strtok() works; strsep() or a hand-written loop is better practice. */
int parse_line(char *line, char **argv, int max_args)
{
    /* TODO */
    (void)line; (void)max_args;
    argv[0] = NULL;
    return 0;
}

/* Run argv[0] with arguments argv as a child process and wait for it.
 * Return:
 *   the child's exit status (0..255) if it exited normally,
 *   128 + signal number if it was killed by a signal,
 *   127 if the program could not be executed (the CHILD must _exit(127) after execvp fails).
 * Requirements: no zombies left behind; the parent must never run execvp itself. */
int run_argv(char **argv)
{
    /* TODO: fork(); in child: execvp() then perror() + _exit(127);
     *       in parent: waitpid() in a loop that retries on EINTR; decode with
     *       WIFEXITED / WEXITSTATUS / WIFSIGNALED / WTERMSIG. */
    (void)argv;
    return -1;
}

/* ======================= interactive shell (provided) ======================= */

static int interactive(void)
{
    char *line = NULL;
    size_t cap = 0;
    char *argv[MAX_ARGS];

    for (;;) {
        printf("mysh> ");
        fflush(stdout);
        if (getline(&line, &cap, stdin) < 0) break;          /* Ctrl-D */
        int n = parse_line(line, argv, MAX_ARGS);
        if (n == 0) continue;
        if (strcmp(argv[0], "exit") == 0) break;
        if (strcmp(argv[0], "cd") == 0) {
            if (n < 2 || chdir(argv[1]) != 0) perror("cd");
            continue;
        }
        int status = run_argv(argv);
        if (status != 0) printf("[exit status %d]\n", status);
    }
    free(line);
    return 0;
}

/* ======================= tests - do not edit below ======================= */

static int run_line(const char *text)
{
    char buf[256];
    char *argv[MAX_ARGS];
    strncpy(buf, text, sizeof buf - 1);
    buf[sizeof buf - 1] = '\0';
    if (parse_line(buf, argv, MAX_ARGS) == 0) return -2;
    return run_argv(argv);
}

static int tests(void)
{
    char l1[] = "ls   -l\t/tmp\n";
    char *av[MAX_ARGS];
    int n = parse_line(l1, av, MAX_ARGS);
    CHECK(n == 3, "parse_line counts 3 words (multiple spaces, tab, newline)");
    CHECK(n == 3 && strcmp(av[0], "ls") == 0 && strcmp(av[1], "-l") == 0 && strcmp(av[2], "/tmp") == 0,
          "parse_line words are correct");
    CHECK(n == 3 && av[3] == NULL, "parse_line NULL-terminates argv");

    char l2[] = "   \n";
    CHECK(parse_line(l2, av, MAX_ARGS) == 0, "parse_line blank line -> 0 words");

    CHECK(run_line("true") == 0, "run 'true' -> 0");
    CHECK(run_line("false") == 1, "run 'false' -> 1");
    CHECK(run_line("test 5 -gt 3") == 0, "arguments are passed (test 5 -gt 3 -> 0)");
    CHECK(run_line("test 1 -gt 3") == 1, "arguments are passed (test 1 -gt 3 -> 1)");
    CHECK(run_line("definitely_not_a_command_42") == 127, "missing program -> 127");
    /* Signal decoding (128 + signo) is not auto-tested: try it by hand in interactive
     * mode with "sleep 30" and then `kill -TERM <pid>` from a second terminal -> expect 143. */

    /* No zombies: every child must have been reaped already. */
    errno = 0;
    pid_t leftover = waitpid(-1, NULL, WNOHANG);
    CHECK(leftover == -1 && errno == ECHILD, "no unreaped children (no zombies)");

    return check_summary("02_mini_shell");
}

int main(int argc, char **argv)
{
    if (argc > 1 && strcmp(argv[1], "--test") == 0) return tests();
    return interactive();
}
