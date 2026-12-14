// SPDX-License-Identifier: GPL-2.0
#include <linux/errno.h>
#include <linux/init.h>
#include <linux/kernel.h>
#include <linux/ktime.h>
#include <linux/list.h>
#include <linux/module.h>
#include <linux/slab.h>

#include "hello1.h"

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Melnychenko Taras");
MODULE_DESCRIPTION("Lab 5: hello1 module exporting print_hello()");

struct hello_entry {
	struct list_head list;
	ktime_t start_time;
	ktime_t end_time;
};

static LIST_HEAD(hello_list);

int print_hello(void)
{
	struct hello_entry *entry;

	entry = kmalloc(sizeof(*entry), GFP_KERNEL);
	if (!entry) {
		pr_err("Failed to allocate memory for hello_entry\n");
		return -ENOMEM;
	}

	entry->start_time = ktime_get();
	pr_info("Hello, world!\n");
	entry->end_time = ktime_get();

	list_add_tail(&entry->list, &hello_list);
	return 0;
}
EXPORT_SYMBOL(print_hello);

static int __init hello1_init(void)
{
	pr_info("hello1 module loaded\n");
	return 0;
}

static void __exit hello1_exit(void)
{
	struct hello_entry *entry, *tmp;
	u64 duration_ns;

	list_for_each_entry_safe(entry, tmp, &hello_list, list) {
		duration_ns = ktime_to_ns(ktime_sub(entry->end_time,
						  entry->start_time));
		pr_info("Print duration: %llu ns\n",
			(unsigned long long)duration_ns);
		list_del(&entry->list);
		kfree(entry);
	}

	pr_info("hello1 module unloaded\n");
}

module_init(hello1_init);
module_exit(hello1_exit);
