// SPDX-License-Identifier: GPL-2.0
/* echodev.c - exercise 10: a character device driver.  /dev/echodev stores the last
 * thing written to it (up to ECHO_BUF bytes) and returns it on read.
 *
 * Trains syllabus outcome xiii ("Implement block and character transfers") and previews the
 * kernel-level homework the syllabus warns can cause kernel panics.
 * Reading: The Linux Kernel Module Programming Guide (sysprog21), chapter "Character Device drivers";
 *          Silberschatz ch. 12.
 *
 * VM ONLY. SNAPSHOT FIRST.
 *   make
 *   sudo insmod echodev.ko
 *   ./test_echodev.sh
 *   sudo rmmod echodev
 *
 * Uses the misc-device API, which creates /dev/echodev automatically and has been stable across
 * kernel versions (unlike class_create(), whose signature changed in 6.4).
 * NOTE: not compiled on the author's machine; your VM build is the real check.
 */
#include <linux/fs.h>
#include <linux/miscdevice.h>
#include <linux/module.h>
#include <linux/mutex.h>
#include <linux/uaccess.h>

#define ECHO_BUF 1024

static char echo_buf[ECHO_BUF];
static size_t echo_len;              /* bytes currently stored */
static DEFINE_MUTEX(echo_lock);      /* two processes may read/write at once - protect the buffer */

/* read(): copy stored bytes starting at *ppos to the user buffer.
 * Return bytes copied, 0 at end-of-data (so `cat` stops), or -EFAULT.
 * RULES: never touch a user pointer directly - use copy_to_user(); advance *ppos. */
static ssize_t echo_read(struct file *f, char __user *ubuf, size_t count, loff_t *ppos)
{
	ssize_t ret = 0;

	mutex_lock(&echo_lock);
	/* TODO:
	 *  if (*ppos >= echo_len) -> ret = 0 (EOF)
	 *  else n = min(count, echo_len - *ppos);
	 *       if (copy_to_user(ubuf, echo_buf + *ppos, n)) -> ret = -EFAULT
	 *       else { *ppos += n; ret = n; }
	 */
	(void)f; (void)ubuf; (void)count; (void)ppos;
	mutex_unlock(&echo_lock);
	return ret;
}

/* write(): replace the stored data with up to ECHO_BUF bytes from the user.
 * Return the number of bytes accepted (returning fewer than count is allowed), or -EFAULT. */
static ssize_t echo_write(struct file *f, const char __user *ubuf, size_t count, loff_t *ppos)
{
	ssize_t ret = -EINVAL;

	mutex_lock(&echo_lock);
	/* TODO: n = min(count, ECHO_BUF); copy_from_user(echo_buf, ubuf, n); echo_len = n; ret = n.
	 * Question: what would happen if you used memcpy() on ubuf instead? */
	(void)f; (void)ubuf; (void)count; (void)ppos;
	mutex_unlock(&echo_lock);
	return ret;
}

static const struct file_operations echo_fops = {
	.owner = THIS_MODULE,
	.read  = echo_read,
	.write = echo_write,
	/* .open / .release are optional here - when would you need them? */
};

static struct miscdevice echo_dev = {
	.minor = MISC_DYNAMIC_MINOR,
	.name  = "echodev",              /* -> /dev/echodev */
	.fops  = &echo_fops,
	.mode  = 0666,                   /* let a normal user read/write it for testing */
};

static int __init echo_init(void)
{
	int err = misc_register(&echo_dev);

	if (err) {
		pr_err("echodev: misc_register failed (%d)\n", err);
		return err;
	}
	pr_info("echodev: ready at /dev/echodev\n");
	return 0;
}

static void __exit echo_exit(void)
{
	misc_deregister(&echo_dev);
	pr_info("echodev: removed\n");
}

module_init(echo_init);
module_exit(echo_exit);
MODULE_LICENSE("GPL");
MODULE_DESCRIPTION("Practice character device: echoes the last write");
