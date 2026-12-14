// SPDX-License-Identifier: GPL-2.0
#include <linux/bug.h>
#include <linux/errno.h>
#include <linux/init.h>
#include <linux/kernel.h>
#include <linux/ktime.h>
#include <linux/list.h>
#include <linux/module.h>
#include <linux/moduleparam.h>
#include <linux/slab.h>

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Melnychenko Taras");
MODULE_DESCRIPTION("Lab 6 Task 1: BUG_ON and NULL pointer dereference analysis");

static unsigned int count = 1;
module_param(count, uint, 0644);
MODULE_PARM_DESC(count, "Number of times to print \"Hello, world!\" (default: 1)");

struct hello_entry {
	struct list_head list;
	ktime_t timestamp;
};

static LIST_HEAD(hello_list);

static void hello_cleanup_list(void)
{
	struct hello_entry *entry, *tmp;

	list_for_each_entry_safe(entry, tmp, &hello_list, list) {
		pr_info("Event timestamp: %llu ns\n",
			(unsigned long long)ktime_to_ns(entry->timestamp));
		list_del(&entry->list);
		kfree(entry);
	}
}

static int __init hello_init(void)
{
	unsigned int i;

	BUG_ON(count > 10);

	if (count == 0 || (count >= 5 && count <= 10))
		pr_warn("Unusual count value: %u\n", count);

	for (i = 0; i < count; i++) {
		struct hello_entry *entry;

		if (i == 4)
			entry = NULL;
		else
			entry = kmalloc(sizeof(*entry), GFP_KERNEL);

		entry->timestamp = ktime_get();
		list_add_tail(&entry->list, &hello_list);
		pr_info("Hello, world! (%u/%u)\n", i + 1, count);
	}

	return 0;
}

static void __exit hello_exit(void)
{
	hello_cleanup_list();
	pr_info("Goodbye, world!\n");
}

module_init(hello_init);
module_exit(hello_exit);
