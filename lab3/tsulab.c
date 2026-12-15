#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/init.h>
#include <linux/proc_fs.h>
#include <linux/seq_file.h>
#include <linux/timekeeping.h>
#include <linux/uaccess.h>

#define PROC_NAME "tsulab"

static struct proc_dir_entry *proc_file;

static int tsulab_show(struct seq_file *m, void *v)
{
    u64 uptime = ktime_get_boottime_seconds();

    seq_printf(m, "Tomsk State University\n");
    seq_printf(m, "System uptime: %llu seconds\n",
               (unsigned long long)uptime);
    return 0;
}

static int tsulab_open(struct inode *inode, struct file *file)
{
    return single_open(file, tsulab_show, NULL);
}

static const struct proc_ops tsulab_proc_ops = {
    .proc_open    = tsulab_open,
    .proc_read    = seq_read,
    .proc_lseek   = seq_lseek,
    .proc_release = single_release,
};

static int __init tsulab_init(void)
{
    pr_info("Welcome to the Tomsk State University\n");

    proc_file = proc_create(PROC_NAME, 0444, NULL, &tsulab_proc_ops);
    if (!proc_file) {
        pr_err("Failed to create /proc/%s\n", PROC_NAME);
        return -ENOMEM;
    }

    pr_info("/proc/%s created\n", PROC_NAME);
    return 0;
}

static void __exit tsulab_exit(void)
{
    proc_remove(proc_file);
    pr_info("Tomsk State University forever!\n");
}

module_init(tsulab_init);
module_exit(tsulab_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Student");
MODULE_DESCRIPTION("TSU Lab: proc file with system uptime");
MODULE_VERSION("1.0");