// SPDX-License-Identifier: GPL-2.0
#include <linux/init.h>
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/moduleparam.h>
#include <linux/list.h>
#include <linux/slab.h>
#include <linux/ktime.h>
#include <linux/errno.h>

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Student");
MODULE_DESCRIPTION("Hello module with kernel time records");

/* Параметр кількості привітань */
static unsigned int times = 1;
module_param(times, uint, 0444);
MODULE_PARM_DESC(times, "Number of Hello world repetitions");

/* Запис про подію */
struct time_record {
	struct list_head entry;
	ktime_t created_at;
};

/* Список записів */
static LIST_HEAD(time_records);

/* Створення нового запису */
static int save_event(void)
{
	struct time_record *record;

	record = kmalloc(sizeof(*record), GFP_KERNEL);
	if (!record)
		return -ENOMEM;

	record->created_at = ktime_get();
	list_add_tail(&record->entry, &time_records);

	return 0;
}

/* Виведення часу та очищення списку */
static void free_events(void)
{
	struct time_record *record, *next;

	list_for_each_entry_safe(record, next, &time_records, entry) {
		pr_info("Recorded time: %lld ns\n",
			(long long)ktime_to_ns(record->created_at));

		list_del(&record->entry);
		kfree(record);
	}
}

/* Ініціалізація модуля */
static int __init hello_start(void)
{
	unsigned int i;
	int result;

	if (times > 10) {
		pr_err("Invalid times value: %u\n", times);
		return -EINVAL;
	}

	if (times == 0 || (times >= 5 && times <= 10))
		pr_warn("Warning: times = %u\n", times);

	for (i = 0; i < times; i++) {
		result = save_event();
		if (result) {
			free_events();
			return result;
		}

		pr_info("Hello, world!\n");
	}

	return 0;
}

/* Завершення роботи модуля */
static void __exit hello_stop(void)
{
	free_events();
	pr_info("Hello module removed\n");
}

module_init(hello_start);
module_exit(hello_stop);
