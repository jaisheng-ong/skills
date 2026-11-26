/* 04_semaphore.c - implement a counting semaphore, then a bounded buffer with it.
 *
 * Trains syllabus outcomes v (critical sections, mutual exclusion, cooperation) and
 * vi ("Implement a semaphore or other synchronization/locking primitive").
 * Reading: OSTEP ch. 26-31 (esp. 30 condition variables, 31 semaphores), Silberschatz ch. 6-7.
 *
 * Build & test:     make 04_semaphore && ./04_semaphore
 * Race detection:   make tsan && ./04_semaphore.tsan     (must print no "DATA RACE" warnings)
 *
 * Rules: build csem_t ONLY from pthread_mutex_t + pthread_cond_t. Do not use <semaphore.h>.
 * NOTE: written without a C compiler on the author's machine; first build in your VM is the real check.
 */
#include <pthread.h>
#include <stdlib.h>
#include "check.h"

/* ---- Part 1: counting semaphore ----------------------------------------- */

typedef struct {
    pthread_mutex_t lock;
    pthread_cond_t  nonzero;
    int value;
} csem_t;

int csem_init(csem_t *s, int initial)
{
    /* TODO: init mutex + condvar, set value. Return 0 on success. */
    (void)s; (void)initial;
    return -1;
}

/* P / wait / down: block while value == 0, then decrement.
 * Why must the wait be inside a `while`, not an `if`? (spurious wakeups + stolen wakeups) */
void csem_wait(csem_t *s)
{
    /* TODO */
    (void)s;
}

/* V / signal / up: increment and wake one waiter. */
void csem_post(csem_t *s)
{
    /* TODO */
    (void)s;
}

void csem_destroy(csem_t *s)
{
    /* TODO */
    (void)s;
}

/* ---- Part 2: bounded buffer (producer/consumer) using ONLY csem_t ------- */

#define BB_CAP 8

typedef struct {
    int items[BB_CAP];
    int head, tail;          /* ring-buffer indices */
    csem_t empty;            /* counts free slots   - initial value? */
    csem_t full;             /* counts filled slots - initial value? */
    csem_t mutex;            /* binary semaphore protecting head/tail/items */
    int occupancy;           /* number of items currently stored (for the test) */
    int max_seen;            /* largest occupancy ever observed (for the test) */
} bbuf_t;

int bb_init(bbuf_t *b)
{
    /* TODO: zero the indices, init the three semaphores with the right values */
    (void)b;
    return -1;
}

/* Insert v; block while the buffer is full.
 * Keep occupancy/max_seen updated INSIDE the mutex. */
void bb_put(bbuf_t *b, int v)
{
    /* TODO: order of waits matters - wait(empty) BEFORE wait(mutex). Why? */
    (void)b; (void)v;
}

/* Remove and return the oldest item; block while the buffer is empty. */
int bb_get(bbuf_t *b)
{
    /* TODO */
    (void)b;
    return 0;
}

void bb_destroy(bbuf_t *b)
{
    /* TODO */
    (void)b;
}

/* ======================= tests - do not edit below ======================= */

#define NTHREADS 8
#define NITERS   100000

static csem_t g_lock;
static long g_counter = 0;

static void *incrementer(void *arg)
{
    (void)arg;
    for (int i = 0; i < NITERS; i++) {
        csem_wait(&g_lock);
        g_counter++;                       /* critical section */
        csem_post(&g_lock);
    }
    return NULL;
}

static csem_t g_order;
static int g_step = 0;

static void *waiter(void *arg)
{
    (void)arg;
    csem_wait(&g_order);                   /* must block until main posts */
    g_step = (g_step == 1) ? 2 : -1;
    return NULL;
}

#define NPROD 4
#define NCONS 4
#define PER_PRODUCER 20000
static bbuf_t g_bb;
static long g_consumed_sum[NCONS];

static void *producer(void *arg)
{
    (void)arg;
    for (int i = 1; i <= PER_PRODUCER; i++) bb_put(&g_bb, i);
    return NULL;
}

static void *consumer(void *arg)
{
    long idx = (long)arg, sum = 0;
    for (int i = 0; i < PER_PRODUCER * NPROD / NCONS; i++) sum += bb_get(&g_bb);
    g_consumed_sum[idx] = sum;
    return NULL;
}

int main(void)
{
    int ok = csem_init(&g_lock, 1) == 0;
    CHECK(ok, "csem_init returns 0");
    if (!ok) {   /* without a working init the threaded tests would be meaningless */
        printf("SKIP  remaining tests need csem_init\n");
        return check_summary("04_semaphore");
    }

    pthread_t t[NTHREADS];
    for (long i = 0; i < NTHREADS; i++) pthread_create(&t[i], NULL, incrementer, NULL);
    for (int i = 0; i < NTHREADS; i++) pthread_join(t[i], NULL);
    CHECK(g_counter == (long)NTHREADS * NITERS, "binary semaphore gives mutual exclusion (800000)");
    csem_destroy(&g_lock);

    csem_init(&g_order, 0);
    pthread_t w;
    pthread_create(&w, NULL, waiter, NULL);
    for (volatile long spin = 0; spin < 20000000; spin++) { }   /* give the waiter time to run */
    g_step = (g_step == 0) ? 1 : -1;       /* waiter must not have passed yet */
    csem_post(&g_order);
    pthread_join(w, NULL);
    CHECK(g_step == 2, "csem_wait on 0 blocks until csem_post (ordering)");
    csem_destroy(&g_order);

    ok = bb_init(&g_bb) == 0;
    CHECK(ok, "bb_init returns 0");
    if (ok) {
        pthread_t p[NPROD], c[NCONS];
        for (long i = 0; i < NCONS; i++) pthread_create(&c[i], NULL, consumer, (void *)i);
        for (long i = 0; i < NPROD; i++) pthread_create(&p[i], NULL, producer, NULL);
        for (int i = 0; i < NPROD; i++) pthread_join(p[i], NULL);
        for (int i = 0; i < NCONS; i++) pthread_join(c[i], NULL);
        long total = 0;
        for (int i = 0; i < NCONS; i++) total += g_consumed_sum[i];
        long expect = (long)NPROD * PER_PRODUCER * (PER_PRODUCER + 1) / 2;
        CHECK(total == expect, "bounded buffer: every produced item consumed exactly once");
        CHECK(g_bb.max_seen <= BB_CAP && g_bb.max_seen > 0, "bounded buffer never exceeds capacity");
        CHECK(g_bb.occupancy == 0, "bounded buffer empty at the end");
        bb_destroy(&g_bb);
    }
    return check_summary("04_semaphore");
}
