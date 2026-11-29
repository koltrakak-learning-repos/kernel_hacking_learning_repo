/*
 * Kernel API lab
 *
 * sched-spin.c: Sleeping in atomic context
 */

#include <linux/module.h>
#include <linux/init.h>
#include <linux/kernel.h>
#include <linux/sched.h>
#include <linux/spinlock.h>
// #include <linux/jiffies.h>

MODULE_DESCRIPTION("Sleep while atomic");
MODULE_AUTHOR("SO2");
MODULE_LICENSE("GPL");

static int sched_spin_init(void)
{
	spinlock_t lock;

	spin_lock_init(&lock);

	/* TODO 0: Use spin_lock to aquire the lock */
	DEFINE_SPINLOCK(lock1);
	spin_lock(&lock1);

	set_current_state(TASK_INTERRUPTIBLE);
	/* Try to sleep for 5 seconds. */
	schedule_timeout(5 * HZ);
	// questo penso sia più chiaro
	// unsigned long timeout_jiffies = msecs_to_jiffies(5000);

	/* TODO 0: Use spin_unlock to release the lock */
	spin_unlock(&lock1);

	return 0;
}

static void sched_spin_exit(void)
{
}

module_init(sched_spin_init);
module_exit(sched_spin_exit);
