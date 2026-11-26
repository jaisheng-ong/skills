/* check.h - tiny test helper shared by the practice exercises.
 * NOTE: written without access to a C compiler; first build in your Linux VM is the real check.
 */
#ifndef CHECK_H
#define CHECK_H

#include <stdio.h>

static int check_failures = 0;
static int check_total = 0;

#define CHECK(cond, msg)                                              \
    do {                                                              \
        check_total++;                                                \
        if (cond) {                                                   \
            printf("PASS  %s\n", (msg));                              \
        } else {                                                      \
            printf("FAIL  %s   (%s:%d)\n", (msg), __FILE__, __LINE__); \
            check_failures++;                                         \
        }                                                             \
        fflush(stdout);                                               \
    } while (0)

/* Call at the end of main(): prints a summary and returns a shell exit code. */
static inline int check_summary(const char *name)
{
    printf("== %s: %d/%d passed ==\n\n", name, check_total - check_failures, check_total);
    return check_failures ? 1 : 0;
}

#endif
