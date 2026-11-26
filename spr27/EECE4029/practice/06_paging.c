/* 06_paging.c - page-replacement simulator + virtual address splitting.
 *
 * Trains syllabus outcomes ix (organize/manage memory), x (virtual memory) and
 * xi ("Implement a simple paging algorithm").
 * Reading: OSTEP ch. 18-22, Silberschatz ch. 9-10.
 *
 * Build & test:  make 06_paging && ./06_paging
 * Do READINESS_CHECK.md Q23-Q25 by hand first; these tests use the same numbers.
 *
 * NOTE: written without a C compiler on the author's machine; first build in your VM is the real check.
 *       Expected fault counts were computed independently with a Python reference model.
 */
#include <stdint.h>
#include "check.h"

#define MAX_FRAMES 64

/* Each function: ref[0..n-1] is the reference string (page numbers >= 0),
 * `frames` (1..MAX_FRAMES) physical frames, all initially empty. Return the number of page faults.
 * A fault on an empty frame counts as a fault (compulsory miss). */

/* FIFO: evict the page that was LOADED earliest. */
int fifo_faults(const int *ref, int n, int frames)
{
    /* TODO */
    (void)ref; (void)n; (void)frames;
    return -1;
}

/* LRU: evict the page whose most recent USE is oldest.
 * Hint: store a "last used at time t" stamp per frame. */
int lru_faults(const int *ref, int n, int frames)
{
    /* TODO */
    (void)ref; (void)n; (void)frames;
    return -1;
}

/* OPT (Belady's optimal): evict the page whose next use is farthest in the future
 * (a page never used again is the best victim). Ties: any choice gives the same count here. */
int opt_faults(const int *ref, int n, int frames)
{
    /* TODO */
    (void)ref; (void)n; (void)frames;
    return -1;
}

/* CLOCK (second chance). Exact convention used by the tests:
 *   - frames sit in a circle with one reference bit each; the hand starts at frame 0;
 *   - HIT:  set that frame's bit to 1; the hand does NOT move;
 *   - MISS: loop { if frame[hand] is empty or its bit == 0: put the page there, set bit = 1,
 *                  advance hand, stop;  else: clear its bit, advance hand }.            */
int clock_faults(const int *ref, int n, int frames)
{
    /* TODO */
    (void)ref; (void)n; (void)frames;
    return -1;
}

/* Split a virtual address into page number and offset for pages of 2^offset_bits bytes.
 * Use only shifts and masks. */
void split_va(uint32_t va, int offset_bits, uint32_t *page, uint32_t *offset)
{
    /* TODO */
    (void)va; (void)offset_bits;
    *page = 0xFFFFFFFFu;
    *offset = 0xFFFFFFFFu;
}

/* Two-level split: | outer (outer_bits) | inner (inner_bits) | offset (off_bits) |, total 32 bits. */
void split_2level(uint32_t va, int outer_bits, int inner_bits, int off_bits,
                  uint32_t *outer, uint32_t *inner, uint32_t *offset)
{
    /* TODO */
    (void)va; (void)outer_bits; (void)inner_bits; (void)off_bits;
    *outer = *inner = *offset = 0xFFFFFFFFu;
}

/* ======================= tests - do not edit below ======================= */

int main(void)
{
    const int ref[] = {7,0,1,2,0,3,0,4,2,3,0,3,2,1,2,0,1,7,0,1};
    const int n = (int)(sizeof ref / sizeof ref[0]);

    CHECK(fifo_faults(ref, n, 3) == 15, "FIFO, 3 frames = 15");
    CHECK(lru_faults(ref, n, 3) == 12, "LRU,  3 frames = 12");
    CHECK(opt_faults(ref, n, 3) == 9, "OPT,  3 frames = 9");
    CHECK(clock_faults(ref, n, 3) == 14, "CLOCK,3 frames = 14");

    CHECK(fifo_faults(ref, n, 4) == 10, "FIFO, 4 frames = 10");
    CHECK(lru_faults(ref, n, 4) == 8, "LRU,  4 frames = 8");
    CHECK(opt_faults(ref, n, 4) == 8, "OPT,  4 frames = 8");
    CHECK(clock_faults(ref, n, 4) == 9, "CLOCK,4 frames = 9");

    const int bel[] = {1,2,3,4,1,2,5,1,2,3,4,5};
    const int bn = (int)(sizeof bel / sizeof bel[0]);
    CHECK(fifo_faults(bel, bn, 3) == 9 && fifo_faults(bel, bn, 4) == 10,
          "Belady's anomaly: FIFO 3 frames = 9, 4 frames = 10");
    CHECK(lru_faults(bel, bn, 4) <= lru_faults(bel, bn, 3), "LRU has no Belady anomaly here");

    const int one[] = {5, 5, 5};
    CHECK(fifo_faults(one, 3, 1) == 1 && clock_faults(one, 3, 1) == 1, "repeated page = 1 fault");

    uint32_t pg, off;
    split_va(0x12345678u, 12, &pg, &off);
    CHECK(pg == 0x12345u && off == 0x678u, "split_va 0x12345678 / 4 KiB -> 0x12345, 0x678");

    uint32_t o, i, f;
    split_2level(0x00403ABCu, 10, 10, 12, &o, &i, &f);
    CHECK(o == 1 && i == 3 && f == 0xABCu, "split_2level 0x00403ABC (10/10/12) -> 1, 3, 0xABC");

    split_2level(0xFFFFFFFFu, 10, 10, 12, &o, &i, &f);
    CHECK(o == 0x3FFu && i == 0x3FFu && f == 0xFFFu, "split_2level all-ones -> 0x3FF, 0x3FF, 0xFFF");

    return check_summary("06_paging");
}
