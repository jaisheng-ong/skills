/* 07_block_char_dma.c - a USER-SPACE MODEL of block I/O, character I/O and DMA.
 *
 * Trains syllabus outcomes xii ("Implement DMA transfers") and xiii ("Implement block and
 * character transfers") at the concept level. This is a SIMULATION: real DMA happens in a
 * kernel driver (e.g. dma_alloc_coherent / dma_map_single in Linux), where a device engine
 * copies memory while the CPU does other work and then raises an interrupt.
 * Here: a worker thread plays the DMA engine, a condition variable plays the interrupt.
 *
 * Reading: Silberschatz ch. 12 (I/O systems), OSTEP ch. 36 (I/O devices).
 * Build & test:  make 07_block_char_dma && ./07_block_char_dma
 *
 * NOTE: written without a C compiler on the author's machine; first build in your VM is the real check.
 */
#include <fcntl.h>
#include <pthread.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <time.h>
#include <unistd.h>
#include "check.h"

/* ---- Part 1: a block device backed by a regular file -------------------- */

#define BLOCK_SIZE 4096

typedef struct {
    int fd;
    size_t nblocks;
} blkdev_t;

/* Create (or truncate) `path` to exactly nblocks * BLOCK_SIZE bytes of zeros
 * (hint: open with O_CREAT|O_TRUNC|O_RDWR, then ftruncate). Return 0 / -1. */
int blkdev_open(blkdev_t *dev, const char *path, size_t nblocks)
{
    /* TODO */
    (void)dev; (void)path; (void)nblocks;
    return -1;
}

/* Read / write exactly one whole block. Return 0 on success, -1 if blockno is out of range
 * or the transfer is short. Use pread/pwrite (why are they nicer than lseek + read here?).
 * Devices only move WHOLE blocks: that is the defining property of a block device. */
int blk_read(const blkdev_t *dev, size_t blockno, void *buf)
{
    /* TODO */
    (void)dev; (void)blockno; (void)buf;
    return -1;
}

int blk_write(const blkdev_t *dev, size_t blockno, const void *buf)
{
    /* TODO */
    (void)dev; (void)blockno; (void)buf;
    return -1;
}

void blkdev_close(blkdev_t *dev)
{
    /* TODO */
    (void)dev;
}

/* ---- Part 2: character-at-a-time transfer ------------------------------ */

/* Copy in_fd to out_fd ONE BYTE PER read()/write() call, like a character device
 * (keyboard, serial port). Return bytes copied or -1. Then compare its speed with
 * copy_blocks below - the gap is the per-transfer (system call) overhead that block
 * transfers and DMA exist to avoid. */
long copy_chars(int in_fd, int out_fd)
{
    /* TODO */
    (void)in_fd; (void)out_fd;
    return -1;
}

/* Same copy using BLOCK_SIZE chunks. Handle short reads/writes properly. */
long copy_blocks(int in_fd, int out_fd)
{
    /* TODO */
    (void)in_fd; (void)out_fd;
    return -1;
}

/* ---- Part 3: simulated DMA engine --------------------------------------- */

typedef struct {
    const unsigned char *src;
    unsigned char *dst;
    size_t len;
    /* completion ("interrupt") signalling: */
    pthread_mutex_t lock;
    pthread_cond_t  done_cv;
    int done;
    pthread_t engine;
} dma_req_t;

/* Start the transfer: initialise lock/condvar/done, then create a thread (the "DMA engine")
 * that copies src -> dst in BLOCK_SIZE chunks and finally sets done = 1 and signals done_cv.
 * Return 0 immediately - the CPU (caller) must be free to do other work meanwhile. */
int dma_start(dma_req_t *r)
{
    /* TODO */
    (void)r;
    return -1;
}

/* Non-blocking poll: has the transfer completed? (lock, read done, unlock) */
int dma_poll(dma_req_t *r)
{
    /* TODO */
    (void)r;
    return 0;
}

/* Block until completion (the "interrupt handler" side), then join the engine thread
 * and destroy the lock/condvar. */
void dma_wait(dma_req_t *r)
{
    /* TODO */
    (void)r;
}

/* ======================= tests - do not edit below ======================= */

static double now_sec(void)
{
    struct timespec t;
    clock_gettime(CLOCK_MONOTONIC, &t);
    return t.tv_sec + t.tv_nsec / 1e9;
}

static int files_equal(const char *a, const char *b)
{
    FILE *fa = fopen(a, "rb"), *fb = fopen(b, "rb");
    int eq = fa && fb;
    while (eq) {
        int ca = fgetc(fa), cb = fgetc(fb);
        if (ca != cb) eq = 0;
        if (ca == EOF || cb == EOF) break;
    }
    if (fa) fclose(fa);
    if (fb) fclose(fb);
    return eq;
}

int main(void)
{
    /* Part 1 */
    blkdev_t dev;
    int ok = blkdev_open(&dev, "disk.img", 16) == 0;
    CHECK(ok, "blkdev_open creates a 16-block image");
    if (ok) {
        struct stat st;
        fstat(dev.fd, &st);
        CHECK(st.st_size == 16 * BLOCK_SIZE, "image size is 16 * 4096 bytes");
        unsigned char w[BLOCK_SIZE], r[BLOCK_SIZE];
        for (int i = 0; i < BLOCK_SIZE; i++) w[i] = (unsigned char)(i * 7);
        CHECK(blk_write(&dev, 5, w) == 0, "write block 5");
        memset(r, 0, sizeof r);
        CHECK(blk_read(&dev, 5, r) == 0 && memcmp(w, r, BLOCK_SIZE) == 0, "read block 5 back");
        CHECK(blk_read(&dev, 4, r) == 0 && r[0] == 0 && r[BLOCK_SIZE - 1] == 0, "block 4 still zeros");
        CHECK(blk_read(&dev, 16, r) == -1 && blk_write(&dev, 99, w) == -1, "out-of-range block -> -1");
        blkdev_close(&dev);
    }

    /* Part 2: make a 256 KiB source file */
    FILE *src = fopen("src.bin", "wb");
    for (int i = 0; i < 256 * 1024; i++) fputc((i * 31 + 7) & 0xFF, src);
    fclose(src);

    int in = open("src.bin", O_RDONLY), out = open("dst_chars.bin", O_CREAT | O_TRUNC | O_WRONLY, 0644);
    double t0 = now_sec();
    long nc = copy_chars(in, out);
    double tc = now_sec() - t0;
    close(in); close(out);
    CHECK(nc == 256 * 1024 && files_equal("src.bin", "dst_chars.bin"), "copy_chars copies 256 KiB exactly");

    in = open("src.bin", O_RDONLY); out = open("dst_blocks.bin", O_CREAT | O_TRUNC | O_WRONLY, 0644);
    t0 = now_sec();
    long nb = copy_blocks(in, out);
    double tb = now_sec() - t0;
    close(in); close(out);
    CHECK(nb == 256 * 1024 && files_equal("src.bin", "dst_blocks.bin"), "copy_blocks copies 256 KiB exactly");
    if (nc > 0 && nb > 0 && tb > 0)
        printf("INFO  char copy %.4fs vs block copy %.4fs  (%.0fx)\n", tc, tb, tc / tb);

    /* Part 3 */
    size_t len = 8u << 20;   /* 8 MiB */
    unsigned char *a = malloc(len), *b = calloc(len, 1);
    for (size_t k = 0; k < len; k++) a[k] = (unsigned char)(k ^ (k >> 8));
    dma_req_t req;
    memset(&req, 0, sizeof req);
    req.src = a; req.dst = b; req.len = len;
    ok = dma_start(&req) == 0;
    CHECK(ok, "dma_start returns 0");
    if (ok) {
        long other_work = 0;
        while (!dma_poll(&req)) other_work++;        /* CPU stays free during the transfer */
        dma_wait(&req);
        CHECK(memcmp(a, b, len) == 0, "DMA copied 8 MiB correctly");
        printf("INFO  CPU did %ld units of other work during the transfer\n", other_work);
    }
    free(a); free(b);
    unlink("disk.img"); unlink("src.bin"); unlink("dst_chars.bin"); unlink("dst_blocks.bin");
    return check_summary("07_block_char_dma");
}
