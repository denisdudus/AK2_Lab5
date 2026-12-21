// SPDX-License-Identifier: GPL-2.0
/*
 * Lab 5, AK-2: hello1 keeps the event list and exports print_hello().
 * Author: Denis Dudus, IO-44
 */

#include <linux/init.h>
#include <linux/module.h>
#include <linux/printk.h>
#include <linux/list.h>
#include <linux/ktime.h>
#include <linux/slab.h>
#include <linux/errno.h>
#include "hello1.h"

MODULE_AUTHOR("Denis Dudus <IO-44>");
MODULE_DESCRIPTION("hello1: exports print_hello() and times every print");
MODULE_LICENSE("GPL");

struct hello_event {
	struct list_head list;
	ktime_t start;
	ktime_t end;
};

static LIST_HEAD(hello_list);

int print_hello(void)
{
	struct hello_event *ev;

	ev = kmalloc(sizeof(*ev), GFP_KERNEL);
	if (!ev)
		return -ENOMEM;

	ev->start = ktime_get();
	pr_info("Hello, world!\n");
	ev->end = ktime_get();
	list_add_tail(&ev->list, &hello_list);

	return 0;
}
EXPORT_SYMBOL(print_hello);

static int __init hello1_init(void)
{
	pr_info("hello1: loaded\n");
	return 0;
}

static void __exit hello1_exit(void)
{
	struct hello_event *ev, *tmp;

	list_for_each_entry_safe(ev, tmp, &hello_list, list) {
		pr_info("hello1: print took %lld ns\n",
			ktime_to_ns(ktime_sub(ev->end, ev->start)));
		list_del(&ev->list);
		kfree(ev);
	}
	pr_info("hello1: unloaded\n");
}

module_init(hello1_init);
module_exit(hello1_exit);
