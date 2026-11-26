/* 05_bankers.c - deadlock avoidance with the Banker's algorithm.
 *
 * Trains syllabus outcomes vii (deadlock, starvation, resource contention) and
 * viii ("Implement deadlock avoidance code for practical situations").
 * Reading: Silberschatz ch. 8 (8.6 Deadlock Avoidance), OSTEP ch. 32.
 *
 * Build & test:  make 05_bankers && ./05_bankers
 * The test data is the classic textbook example; bankers_input.txt holds the same state.
 * Do the same problem BY HAND first (READINESS_CHECK.md Q22), then code it.
 *
 * NOTE: written without a C compiler on the author's machine; first build in your VM is the real check.
 */
#include <stdbool.h>
#include <string.h>
#include "check.h"

#define MAXP 16
#define MAXR 16

typedef struct {
    int n;                  /* number of processes */
    int m;                  /* number of resource types */
    int avail[MAXR];
    int max[MAXP][MAXR];
    int alloc[MAXP][MAXR];
} state_t;

/* need[i][j] = max[i][j] - alloc[i][j] */
void compute_need(const state_t *s, int need[MAXP][MAXR])
{
    /* TODO */
    (void)s; (void)need;
}

/* Safety algorithm. If the state is safe, write a safe sequence of process
 * indices into seq[0..n-1] and return true; otherwise return false.
 * (Work = Available; repeatedly find an unfinished i with Need_i <= Work,
 *  then Work += Alloc_i and mark i finished.) */
bool is_safe(const state_t *s, int seq[MAXP])
{
    /* TODO */
    (void)s; (void)seq;
    return false;
}

/* Resource-request algorithm for process pid asking for req[0..m-1].
 * Return  -1  if req exceeds pid's declared Need (error),
 *          0  if the process must wait (resources not available, OR granting would be unsafe),
 *          1  if granted (state updated).
 * If the request is denied, the state must be left EXACTLY as it was. */
int request(state_t *s, int pid, const int req[MAXR])
{
    /* TODO: check against need, check against avail, pretend to allocate,
     *       run is_safe, roll back if unsafe. */
    (void)s; (void)pid; (void)req;
    return -1;
}

/* Read a state from a text file in this format (whitespace separated):
 *   n m
 *   avail[0..m-1]
 *   n rows of alloc
 *   n rows of max
 * Return 0 on success, -1 on any error (missing file, short read, n/m out of range).
 * Use fopen/fscanf and check every return value. */
int load_state(const char *path, state_t *s)
{
    /* TODO */
    (void)path; (void)s;
    return -1;
}

/* ======================= tests - do not edit below ======================= */

static state_t textbook(void)
{
    state_t s = { .n = 5, .m = 3, .avail = {3, 3, 2},
        .alloc = {{0,1,0},{2,0,0},{3,0,2},{2,1,1},{0,0,2}},
        .max   = {{7,5,3},{3,2,2},{9,0,2},{2,2,2},{4,3,3}} };
    return s;
}

/* Independent check that seq really is a safe sequence for s. */
static bool valid_sequence(const state_t *s, const int seq[MAXP])
{
    int work[MAXR];
    bool used[MAXP] = {false};
    memcpy(work, s->avail, sizeof work);
    for (int k = 0; k < s->n; k++) {
        int i = seq[k];
        if (i < 0 || i >= s->n || used[i]) return false;
        for (int j = 0; j < s->m; j++)
            if (s->max[i][j] - s->alloc[i][j] > work[j]) return false;
        for (int j = 0; j < s->m; j++) work[j] += s->alloc[i][j];
        used[i] = true;
    }
    return true;
}

int main(void)
{
    state_t s = textbook();
    int need[MAXP][MAXR] = {{0}};
    compute_need(&s, need);
    CHECK(need[0][0] == 7 && need[0][1] == 4 && need[0][2] == 3 &&
          need[4][0] == 4 && need[4][1] == 3 && need[4][2] == 1, "compute_need (P0 = 7 4 3, P4 = 4 3 1)");

    int seq[MAXP];
    for (int i = 0; i < MAXP; i++) seq[i] = -1;
    CHECK(is_safe(&s, seq), "textbook state is safe");
    CHECK(valid_sequence(&s, seq), "returned sequence is a genuine safe sequence");

    int too_much[MAXR] = {2, 0, 0};            /* P1 needs only 1 more A */
    state_t before = s;
    CHECK(request(&s, 1, too_much) == -1, "request above declared need -> -1");
    CHECK(memcmp(&before, &s, sizeof s) == 0, "error request leaves state unchanged");

    int r1[MAXR] = {1, 0, 2};
    CHECK(request(&s, 1, r1) == 1, "P1 requests (1,0,2) -> granted");
    CHECK(s.avail[0] == 2 && s.avail[1] == 3 && s.avail[2] == 0, "available becomes (2,3,0)");

    int r4[MAXR] = {3, 3, 0};
    before = s;
    CHECK(request(&s, 4, r4) == 0, "then P4 requests (3,3,0) -> wait (not available)");
    CHECK(memcmp(&before, &s, sizeof s) == 0, "denied request leaves state unchanged");

    int r0[MAXR] = {0, 2, 0};
    CHECK(request(&s, 0, r0) == 0, "then P0 requests (0,2,0) -> wait (would be UNSAFE)");
    CHECK(memcmp(&before, &s, sizeof s) == 0, "unsafe request rolled back");

    state_t f;
    memset(&f, 0, sizeof f);
    state_t t = textbook();
    CHECK(load_state("bankers_input.txt", &f) == 0, "load_state reads bankers_input.txt");
    CHECK(f.n == 5 && f.m == 3 && memcmp(f.alloc, t.alloc, sizeof t.alloc) == 0 &&
          memcmp(f.max, t.max, sizeof t.max) == 0 && memcmp(f.avail, t.avail, sizeof t.avail) == 0,
          "loaded state matches the textbook state");
    CHECK(load_state("no_such_file.txt", &f) == -1, "load_state missing file -> -1");

    return check_summary("05_bankers");
}
