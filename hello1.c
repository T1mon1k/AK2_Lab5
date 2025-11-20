// SPDX-License-Identifier: GPL-2.0
#include <linux/init.h>
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/slab.h>
#include <linux/list.h>
#include <linux/ktime.h>
#include "hello1.h"

MODULE_LICENSE("GPL");
MODULE_AUTHOR("IO-35 Spivak Artem");
MODULE_DESCRIPTION("Hello1: working with a list and time tracking.");
MODULE_VERSION("2.0");

struct hello_record {
	struct list_head link;
	u32 seq_no;
	ktime_t time_start;
	ktime_t time_end;
};

static LIST_HEAD(records_head);
static u32 calls_total;

void print_hello(void)
{
	struct hello_record *rec;

	rec = kmalloc(sizeof(*rec), GFP_KERNEL);
	if (!rec) {
		pr_err("Hello1 failed: unable to allocate hello_record\n");
		return;
	}

	rec->seq_no = ++calls_total;
	rec->time_start = ktime_get();
	pr_info("Hello, world! (call #%u)\n", rec->seq_no);
	rec->time_end = ktime_get();
	list_add_tail(&rec->link, &records_head);
}
EXPORT_SYMBOL(print_hello);

static int __init hello1_init(void)
{
	pr_info("Hello1: loaded successfully\n");
	return 0;
}

static void __exit hello1_exit(void)
{
	struct hello_record *rec, *tmp;
	u32 freed = 0;

	list_for_each_entry_safe(rec, tmp, &records_head, link) {
		s64 diff_ns = ktime_to_ns(ktime_sub(rec->time_end,
			rec->time_start));

		pr_info("Hello1: invocation #%u duration = %lld ns\n",
			rec->seq_no, (long long)diff_ns);
		list_del(&rec->link);
		kfree(rec);
		freed++;
	}
	pr_info("Hello1: unloaded successfully, total calls=%u, freed=%u entries\n",
		calls_total, freed);
}

module_init(hello1_init);
module_exit(hello1_exit);
