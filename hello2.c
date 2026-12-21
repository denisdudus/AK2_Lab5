// SPDX-License-Identifier: GPL-2.0
/*
 * Lab 5, AK-2: hello2 takes the howmany parameter and calls print_hello().
 * Author: Denis Dudus, IO-44
 */

#include <linux/init.h>
#include <linux/module.h>
#include <linux/moduleparam.h>
#include <linux/printk.h>
#include <linux/errno.h>
#include "hello1.h"

MODULE_AUTHOR("Denis Dudus <IO-44>");
MODULE_DESCRIPTION("hello2: calls print_hello() from hello1 howmany times");
MODULE_LICENSE("GPL");

static unsigned int howmany = 1;
module_param(howmany, uint, 0444);
MODULE_PARM_DESC(howmany,
		 "How many times to call print_hello() (default 1, max 10)");

static int __init hello2_init(void)
{
	unsigned int i;
	int ret;

	if (howmany > 10) {
		pr_err("hello2: howmany=%u is greater than 10, not loading\n",
		       howmany);
		return -EINVAL;
	}

	if (howmany == 0 || (howmany >= 5 && howmany <= 10))
		pr_warn("hello2: howmany=%u, check the value\n", howmany);

	for (i = 0; i < howmany; i++) {
		ret = print_hello();
		if (ret) {
			pr_err("hello2: print_hello() failed: %d\n", ret);
			return ret;
		}
	}

	pr_info("hello2: loaded, howmany=%u\n", howmany);
	return 0;
}

static void __exit hello2_exit(void)
{
	pr_info("hello2: unloaded\n");
}

module_init(hello2_init);
module_exit(hello2_exit);
