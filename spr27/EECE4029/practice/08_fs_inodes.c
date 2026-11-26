/* 08_fs_inodes.c - inodes, links, directories and file descriptors, observed from user space.
 *
 * Trains syllabus outcomes xiv (how files and directory structures are stored) and
 * xv (fragmentation, inodes, file descriptors).
 * Reading: OSTEP ch. 39-40, Silberschatz ch. 13-15. man 2 stat / link / symlink / lseek, man 3 readdir.
 *
 * Build & test:  make 08_fs_inodes && ./08_fs_inodes
 * NOTE: written without a C compiler on the author's machine; first build in your VM is the real check.
 */
#include <dirent.h>
#include <fcntl.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
#include "check.h"

/* Return 1 if a and b name the same file (same device AND same inode number), 0 if not,
 * -1 on error. Follow symlinks (stat, not lstat). */
int same_file(const char *a, const char *b)
{
    /* TODO */
    (void)a; (void)b;
    return -1;
}

/* Return the hard-link count of path (st_nlink), or -1 on error. */
long link_count(const char *path)
{
    /* TODO */
    (void)path;
    return -1;
}

/* Return 1 if path itself is a symbolic link (use lstat + S_ISLNK), 0 if not, -1 on error. */
int is_symlink(const char *path)
{
    /* TODO */
    (void)path;
    return -1;
}

/* Count this process's open file descriptors by listing /proc/self/fd with
 * opendir/readdir. Skip "." and "..", and do NOT count the descriptor that
 * opendir itself is using (hint: dirfd()). Return the count or -1. */
int count_open_fds(void)
{
    /* TODO */
    return -1;
}

/* Count regular files directly inside dir (not recursive). Return count or -1.
 * Use readdir + stat on "dir/name" (build the path with snprintf). */
int count_regular_files(const char *dir)
{
    /* TODO */
    (void)dir;
    return -1;
}

/* Demonstrate that a parent and child created by fork() SHARE the file offset of an
 * inherited descriptor:
 *   open (create/truncate) path; fork; child writes 5 bytes and _exit(0)s;
 *   parent waits, then returns its own lseek(fd, 0, SEEK_CUR).
 * Return that offset (it should be 5 - why?), or -1 on error. */
long fork_shared_offset(const char *path)
{
    /* TODO */
    (void)path;
    return -1;
}

/* ======================= tests - do not edit below ======================= */

int main(void)
{
    const char *dir = "fs_test_dir";
    mkdir(dir, 0755);
    FILE *f = fopen("fs_test_dir/a.txt", "w");
    fputs("hello inode\n", f);
    fclose(f);
    unlink("fs_test_dir/hard.txt");
    unlink("fs_test_dir/soft.txt");
    link("fs_test_dir/a.txt", "fs_test_dir/hard.txt");
    symlink("a.txt", "fs_test_dir/soft.txt");

    CHECK(same_file("fs_test_dir/a.txt", "fs_test_dir/hard.txt") == 1, "hard link = same inode");
    CHECK(same_file("fs_test_dir/a.txt", "fs_test_dir/soft.txt") == 1, "stat follows symlink to same inode");
    CHECK(same_file("fs_test_dir/a.txt", "08_fs_inodes.c") == 0, "different files differ");
    CHECK(link_count("fs_test_dir/a.txt") == 2, "link count is 2 after one hard link");
    CHECK(is_symlink("fs_test_dir/soft.txt") == 1 && is_symlink("fs_test_dir/hard.txt") == 0,
          "lstat tells symlink from hard link");
    CHECK(count_regular_files(dir) == 2, "directory holds 2 regular files (symlink is not one)");

    int before = count_open_fds();
    int fd = open("fs_test_dir/a.txt", O_RDONLY);
    int after = count_open_fds();
    close(fd);
    CHECK(before >= 3, "at least stdin/stdout/stderr are open");
    CHECK(after == before + 1, "open() adds exactly one descriptor");

    CHECK(fork_shared_offset("fs_test_dir/offset.txt") == 5, "fork: parent sees child's offset (5)");

    unlink("fs_test_dir/hard.txt");
    CHECK(link_count("fs_test_dir/a.txt") == 1, "unlink of a hard link decrements the count");
    unlink("fs_test_dir/soft.txt"); unlink("fs_test_dir/a.txt"); unlink("fs_test_dir/offset.txt");
    rmdir(dir);
    return check_summary("08_fs_inodes");
}
