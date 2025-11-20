// SPDX-License-Identifier: GPL-2.0
#include <linux/init.h>
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/moduleparam.h>
#include <linux/errno.h>
#include "hello1.h"

MODULE_LICENSE("GPL");
MODULE_AUTHOR("IO-35 Spivak Artem");
MODULE_DESCRIPTION("Hello2: parameterized caller of print_hello()");
MODULE_VERSION("2.0");

static unsigned int repeat = 1;
module_param(repeat, uint, 0444);
MODULE_PARM_DESC(repeat, "Number of times to invoke print_hello() (uint)");

static int __init hello2_init(void)
{
	u32 i;

	if (repeat == 0 || (repeat >= 5 && repeat <= 10))
		pr_warn("Hello2: repeat=%u is in warning range\n", repeat);
	else if (repeat > 10) {
		pr_err("Hello2: repeat=%u is too large (>10)\n", repeat);
		return -EINVAL;
	}

	for (i = 0; i < repeat; i++)
		print_hello();

	pr_info("Hello2: print_hello() has been called %u times\n", repeat);
	return 0;
}

static void __exit hello2_exit(void)
{
	pr_info("Hello2: unloaded successfully\n");
}

module_init(hello2_init);
module_exit(hello2_exit);
