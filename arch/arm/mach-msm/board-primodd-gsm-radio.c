/*
 * Copyright (C) 2009 Google, Inc.
 * Copyright (C) 2009 HTC Corporation.
 *
 * This software is licensed under the terms of the GNU General Public
 * License version 2, as published by the Free Software Foundation, and
 * may be copied, distributed, and modified under those terms.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 */

#include <linux/miscdevice.h>
#include <linux/platform_device.h>
#include <linux/module.h>
#include <linux/device.h>
#include <linux/delay.h>
#include <linux/gpio.h>
#include <asm/mach-types.h>
#include <linux/io.h>

#include "proc_comm.h"
#include "board-primodd.h"
#include <linux/tty.h>
#include <mach/msm_serial_hs.h>


#define MODULE_NAME "[GSM_RADIO]" /* HTC version */

struct class *gsm_class;
static struct miscdevice gsm_radio_misc = {
	.minor = MISC_DYNAMIC_MINOR,
	.name = "htc-gsm_radio",
};

#ifdef CONFIG_IMC_UART2DM_HANDSHAKE
u8 radio_state = 0;
u8 modem_fatal = 0;
extern int wakeup_irq;
#endif

unsigned int radio_online_log_flag = 0;
int fatal_irq;
int fatal_irq_ret = -1;

#define TLMMGPIO1_BASE        0xA9000000
#define TMUX_EBI2_REG        0x0204
void __iomem *tmux_ebi2_cfg_ptr = 0;
void radio_online_log(void);

static struct work_struct send_uevt_wq;
static struct workqueue_struct *workqueue;

static inline void enable_uart2dm(int enable)
{
	//step1: unconfig the UART2DM over GPIO lines 19,20,21,108
	//step2: set TMUX_EBI2 register with 0x10
	tmux_ebi2_cfg_ptr = ioremap_nocache(TLMMGPIO1_BASE + TMUX_EBI2_REG, sizeof(uint32_t));
	if (!tmux_ebi2_cfg_ptr)	{
		printk(KERN_WARNING MODULE_NAME "ioremap failed!\n");
		return;
	}

	if (enable)
		writel_relaxed(0x10, tmux_ebi2_cfg_ptr);
	else
		writel_relaxed(0x0, tmux_ebi2_cfg_ptr);

	iounmap(tmux_ebi2_cfg_ptr);
}

static uint32_t primodd_gsm_radio_on_table[] = {
	GPIO_CFG(PRIMODD_GPIO_XMM_AP_WAKE, 0, GPIO_CFG_INPUT, GPIO_CFG_NO_PULL, GPIO_CFG_2MA),
	GPIO_CFG(PRIMODD_GPIO_AP_XMM_WAKE, 0, GPIO_CFG_OUTPUT, GPIO_CFG_NO_PULL, GPIO_CFG_2MA),
	GPIO_CFG(PRIMODD_GPIO_XMM_AP_FATAL, 0, GPIO_CFG_INPUT, GPIO_CFG_NO_PULL, GPIO_CFG_2MA),
	GPIO_CFG(PRIMODD_GPIO_AP_XMM_FATAL, 0, GPIO_CFG_OUTPUT, GPIO_CFG_NO_PULL, GPIO_CFG_2MA),
	GPIO_CFG(PRIMODD_GPIO_XMM_AP_STATUS, 0, GPIO_CFG_INPUT, GPIO_CFG_NO_PULL, GPIO_CFG_2MA),
	GPIO_CFG(PRIMODD_GPIO_AP_XMM_STATUS, 0, GPIO_CFG_OUTPUT, GPIO_CFG_NO_PULL, GPIO_CFG_2MA),
	GPIO_CFG(PRIMODD_GPIO_XMM_PWR_ONOFF, 0, GPIO_CFG_OUTPUT, GPIO_CFG_NO_PULL, GPIO_CFG_2MA),
	GPIO_CFG(PRIMODD_GPIO_XMM_PWR_EN, 0, GPIO_CFG_OUTPUT, GPIO_CFG_NO_PULL, GPIO_CFG_2MA),
	GPIO_CFG(PRIMODD_GPIO_XMM_RESET, 0, GPIO_CFG_OUTPUT, GPIO_CFG_NO_PULL, GPIO_CFG_4MA),
};

static uint32_t primodd_gsm_radio_off_table[] = {
	GPIO_CFG(PRIMODD_GPIO_XMM_AP_WAKE, 0, GPIO_CFG_INPUT, GPIO_CFG_PULL_DOWN, GPIO_CFG_2MA),
	GPIO_CFG(PRIMODD_GPIO_AP_XMM_WAKE, 0, GPIO_CFG_OUTPUT, GPIO_CFG_NO_PULL, GPIO_CFG_2MA),
	GPIO_CFG(PRIMODD_GPIO_XMM_AP_FATAL, 0, GPIO_CFG_INPUT, GPIO_CFG_PULL_DOWN, GPIO_CFG_2MA),
	GPIO_CFG(PRIMODD_GPIO_AP_XMM_FATAL, 0, GPIO_CFG_OUTPUT, GPIO_CFG_NO_PULL, GPIO_CFG_2MA),
	GPIO_CFG(PRIMODD_GPIO_XMM_AP_STATUS, 0, GPIO_CFG_INPUT, GPIO_CFG_PULL_DOWN, GPIO_CFG_2MA),
	GPIO_CFG(PRIMODD_GPIO_AP_XMM_STATUS, 0, GPIO_CFG_OUTPUT, GPIO_CFG_NO_PULL, GPIO_CFG_2MA),
	GPIO_CFG(PRIMODD_GPIO_XMM_PWR_ONOFF, 0, GPIO_CFG_OUTPUT, GPIO_CFG_NO_PULL, GPIO_CFG_2MA),
	GPIO_CFG(PRIMODD_GPIO_XMM_PWR_EN, 0, GPIO_CFG_OUTPUT, GPIO_CFG_NO_PULL, GPIO_CFG_2MA),
	GPIO_CFG(PRIMODD_GPIO_XMM_RESET, 0, GPIO_CFG_OUTPUT, GPIO_CFG_NO_PULL, GPIO_CFG_4MA),
};

static void config_gsm_radio_table(uint32_t *table, int len)
{
	int n, rc;
	for (n = 0; n < len; n++) {
		rc = gpio_tlmm_config(table[n], GPIO_CFG_ENABLE);
		if (rc) {
			pr_err("%s: gpio_tlmm_config(%#x)=%d\n",
				__func__, table[n], rc);
			break;
		}
	}
}

static void send_uevent_work(struct work_struct *work)
{
	printk(KERN_INFO MODULE_NAME "%s+\n",__func__);

	if (gpio_get_value(PRIMODD_GPIO_XMM_AP_FATAL)) {
		msleep(10);
		if (gpio_get_value(PRIMODD_GPIO_XMM_AP_FATAL)) {
			msleep(10);
			if (gpio_get_value(PRIMODD_GPIO_XMM_AP_FATAL)) {
				modem_fatal = 1;
				disable_irq_nosync(fatal_irq);
				if (wakeup_irq>=0)
					disable_irq_nosync(wakeup_irq);
				printk(KERN_INFO MODULE_NAME "%s send uevent\n",__func__);
				kobject_uevent(&gsm_radio_misc.this_device->kobj, KOBJ_CHANGE);
			}
		}
	}
}

static irqreturn_t imc_fatal_isr(int irq, void *dev)
{
	if (radio_state)
		queue_work(workqueue, &send_uevt_wq);

	return IRQ_HANDLED;
}

void radio_on(void)
{
	u16 retries=0;

	printk(KERN_INFO MODULE_NAME "radio_on+\n");

	radio_online_log();

	//gpio_set_value(PRIMODD_GPIO_XMM_PWR_ONOFF, 1);
	gpio_set_value(PRIMODD_GPIO_XMM_PWR_EN, 1);

	msleep(2000);

	gpio_set_value(PRIMODD_GPIO_XMM_RESET, 1);

	//msleep(100);

	config_gsm_radio_table(primodd_gsm_radio_on_table, ARRAY_SIZE(primodd_gsm_radio_on_table));

#ifdef CONFIG_IMC_UART2DM_HANDSHAKE
    while(!gpio_get_value(PRIMODD_GPIO_XMM_AP_STATUS)){
		if (retries>=3000){
			printk(KERN_INFO MODULE_NAME "%s wait for BB_STATUS + timeout -30s\n",__FUNCTION__);
			return;
		}

		// reset BB_RESET pin after 3.5 seconds of power on failed
		if (retries == 350){
			gpio_set_value(PRIMODD_GPIO_XMM_RESET, 0);
			msleep(60);
			gpio_set_value(PRIMODD_GPIO_XMM_RESET, 1);
		}

		// reset BB_RESET pin after 7 seconds of power on failed
		if (retries == 700){
			gpio_set_value(PRIMODD_GPIO_XMM_RESET, 0);
			msleep(60);
			gpio_set_value(PRIMODD_GPIO_XMM_RESET, 1);
		}

		msleep(10);
		retries++;
	}
	printk(KERN_INFO MODULE_NAME "BB_STATUS +\n");
#endif
	enable_uart2dm(1);

	radio_state = 1;

	fatal_irq = gpio_to_irq(PRIMODD_GPIO_XMM_AP_FATAL);

	fatal_irq_ret = request_irq(fatal_irq, imc_fatal_isr, IRQF_TRIGGER_RISING, "msm_hs_fatal", gsm_radio_misc.this_device);
	if (unlikely(fatal_irq_ret))
		printk(KERN_INFO MODULE_NAME "request XMM_AP_FATAL irq failed!");
	else
		irq_set_irq_wake(fatal_irq, 1);

	modem_fatal = 0;

	printk(KERN_INFO MODULE_NAME "radio_on-\n");
}

void radio_off(void)
{
	printk(KERN_INFO MODULE_NAME "radio_off+\n");

	if (!fatal_irq_ret) {
		irq_set_irq_wake(fatal_irq, 0);
		free_irq(fatal_irq, gsm_radio_misc.this_device);
		fatal_irq_ret = -1;
	}

	enable_uart2dm(0);

	gpio_set_value(PRIMODD_GPIO_XMM_PWR_EN, 0);
	gpio_set_value(PRIMODD_GPIO_XMM_RESET, 0);
	gpio_set_value(PRIMODD_GPIO_XMM_PWR_ONOFF, 0);

	config_gsm_radio_table(primodd_gsm_radio_off_table, ARRAY_SIZE(primodd_gsm_radio_off_table));

	gpio_set_value(PRIMODD_GPIO_AP_XMM_WAKE, 0);
	gpio_set_value(PRIMODD_GPIO_AP_XMM_STATUS, 0);
	gpio_set_value(PRIMODD_GPIO_AP_XMM_FATAL, 0);

	radio_state = 0;

	printk(KERN_INFO MODULE_NAME "radio_off-\n");
}

void radio_online_log(void)
{
	printk("radio_online_log_flag = %x\n", radio_online_log_flag);

	if (radio_online_log_flag)
		gpio_set_value(PRIMODD_GPIO_XMM_USB_SEL, 1);
}

static ssize_t htc_gsm_radio_show(struct device *dev, struct device_attribute *attr, char *buf)
{
	int ret = -EINVAL;
	ret = sprintf(buf, "%d", radio_state);

	return ret;
}

static ssize_t htc_gsm_radio_store(struct device *dev, struct device_attribute *attr, const char *buf, size_t size)
{
	int i;
	i = simple_strtoul(buf, NULL, 10);
	printk(KERN_INFO MODULE_NAME "%s\n",__func__);
	if (i){
		radio_on();
	}
	else{
		radio_off();
	}

	return size;
}

static DEVICE_ATTR(set_radio, S_IRUGO | S_IWUSR, htc_gsm_radio_show, htc_gsm_radio_store);

static int __init imc_set_log(char *line)
{
	if (!strcmp("1", line))
		radio_online_log_flag = 1;
	return 1;
}

__setup("imc_online_log=", imc_set_log);

static int __init gsm_radio_init(void) {
	int ret;
	printk(KERN_INFO MODULE_NAME "gsm_radio_init()\n");

	radio_online_log();

	ret = misc_register(&gsm_radio_misc);
	if (ret < 0) {
		printk(KERN_WARNING MODULE_NAME "failed to register misc device!\n");
		goto err_misc_register;
	}

	gsm_class = class_create(THIS_MODULE, "gsm_radio");
	if (IS_ERR(gsm_class)) {
		ret = PTR_ERR(gsm_class);
		gsm_class = NULL;
		printk(KERN_WARNING MODULE_NAME "class_create failed!\n");
		goto err_class_create;
	}

	gsm_radio_misc.this_device = device_create(gsm_class, NULL, 0 , NULL, "pwr_ctl");
	if (IS_ERR(gsm_radio_misc.this_device)) {
		ret = PTR_ERR(gsm_radio_misc.this_device);
		gsm_radio_misc.this_device = NULL;
		printk(KERN_WARNING MODULE_NAME "device_create failed!\n");
		goto err_device_create;
	}

	ret = device_create_file(gsm_radio_misc.this_device, &dev_attr_set_radio);
	if (ret < 0) {
		printk(KERN_WARNING MODULE_NAME "devices_create_file failed!\n");
		goto err_device_create_file;
	}

	radio_off();

	workqueue = create_singlethread_workqueue("modem_fatal_workqueue");
	if (!workqueue) {
		pr_err("cannot create workqueue\n");
		goto err_device_create_file;
	}

	INIT_WORK(&send_uevt_wq, send_uevent_work);

	return 0;

err_device_create_file:
	device_destroy(gsm_class, 0);
err_device_create:
	class_destroy(gsm_class);
err_class_create:
	misc_deregister(&gsm_radio_misc);
err_misc_register:
	return ret;
}

static void __exit gsm_radio_exit(void) {
	int ret;

	if (workqueue)
		destroy_workqueue(workqueue);

	device_remove_file(gsm_radio_misc.this_device, &dev_attr_set_radio);
	device_destroy(gsm_class, 0);
	class_destroy(gsm_class);

	ret = misc_deregister(&gsm_radio_misc);
	if (ret < 0)
		printk(KERN_WARNING MODULE_NAME"failed to unregister misc device!\n");
}

late_initcall(gsm_radio_init);
module_exit(gsm_radio_exit);

MODULE_AUTHOR("Ceci Wu <ceci_wu@htc.com>");
MODULE_DESCRIPTION("HTC GSM RADIO driver");
MODULE_LICENSE("GPL");

