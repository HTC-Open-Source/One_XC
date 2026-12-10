/* audio-gpio.c - some mic-select and amp-enable gpio driver
 *
 * Copyright (C) 2008-2012 HTC Corporation.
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
 * Owner: Octagram Sun (octagram_sun@htc.com) HTCC_SSD3 Audio_Team
 * Version: alpha 1
 */

#include <linux/slab.h>
#include <asm/uaccess.h>
#include <linux/input.h>
#include <asm/mach-types.h>
#include <asm/gpio.h>
#include <linux/delay.h>
#include <linux/proc_fs.h>
#include <linux/string.h>
#include <linux/ctype.h>
#include "proc_comm.h"

#define AUDIOGPIO_DBG(x...) //printk(KERN_DEBUG "[AUD][GPIO] " x)
#define AUDIOGPIO_INF(x...) printk(KERN_INFO "[AUD][GPIO] " x)
#define AUDIOGPIO_ERR(x...) printk(KERN_ERR "[AUD][GPIO ERR] " x)
#define AUDIOGPIO_WRN(x...) printk(KERN_WARNING "[AUD][GPIO] " x)

#define  GPIO_AUD_HP_EN				69
#define  GPIO_AUD_SPK_EN			10
#define  SMIC_GPIO				PM_GPIO_11
#define  SMIC_GPIO_DRIVER_STRENGTH		PM_GPIO_OUT_BUFFER_MEDIUM
#define  SMIC_GPIO_SOURCE			PM_GPIO_SOURCE_GND
#define  SMIC_GPIO_VOLTAGE_SOURCE		PM_GPIO_VIN4

/************************** pmic gpio *******************************
 * This program is come from the SRC of radio.img {{{{{{{{{{{{{{{{{{{
 ********************************************************************/
/*! \enum pm_gpio_which_type
 *  \brief Type definition for different GPIOs
 */
enum pm_gpio_which_type
{
	PM_GPIO_1,
	PM_GPIO_2,
	PM_GPIO_3,
	PM_GPIO_4,
	PM_GPIO_5,
	PM_GPIO_6,
	PM_GPIO_7,
	PM_GPIO_8,
	PM_GPIO_9,
	PM_GPIO_10,
	PM_GPIO_11,
};

/*! \enum pm_gpio_voltage_source_type
 *  \brief Select voltage source
 */
enum pm_gpio_voltage_source_type
{
	PM_GPIO_VIN0,
	PM_GPIO_VIN1,
	PM_GPIO_VIN2,
	PM_GPIO_VIN3,
	PM_GPIO_VIN4,
	PM_GPIO_VIN5,
	PM_GPIO_VIN6,
	PM_GPIO_VIN7,
	PM_GPIO_VOLTAGE_SOURCE_TYPE__INVALID
};

/*! \enum pm_gpio_mode_OnOff_type
 *  \brief Enable/Disable mode selection
 */
enum pm_gpio_mode_OnOff_type
{
	PM_GPIO_MODE_DISABLE,
	PM_GPIO_MODE_ENABLE,
	PM_GPIO_MODE_ONOFF_TYPE__INVALID,
};

/*! \enum pm_gpio_out_buffer_config_type
 *  \brief select Output buffer configuration
 */
enum pm_gpio_out_buffer_config_type
{
	PM_GPIO_OUT_BUFFER_CONFIG_CMOS,
	PM_GPIO_OUT_BUFFER_CONFIG_OPEN_DRAIN,
	PM_GPIO_OUT_BUFFER_CONFIG_INVALID,
};

/*! \enum pm_gpio_out_buffer_drive_strength_type
 *  \brief select output buffer strength
 */
enum pm_gpio_out_buffer_drive_strength_type
{
	PM_GPIO_OUT_BUFFER_OFF,
	PM_GPIO_OUT_BUFFER_HIGH,
	PM_GPIO_OUT_BUFFER_MEDIUM,
	PM_GPIO_OUT_BUFFER_LOW,
	PM_GPIO_OUT_BUFFER_DRIVE_STRENGTH__INVALID,
};


/*! \enum pm_gpio_current_source_pulls_type
 *  \brief select current source pulls type
 */
enum pm_gpio_current_source_pulls_type
{
	PM_GPIO_I_SOURCE_PULL_UP_30uA,
	PM_GPIO_I_SOURCE_PULL_UP_1_5uA,
	PM_GPIO_I_SOURCE_PULL_UP_31_5uA,
	PM_GPIO_I_SOURCE_PULL_UP_1_5uA_PLUS_30uA_BOOST,
	PM_GPIO_I_SOURCE_PULL_DOWN_10uA,
	PM_GPIO_I_SOURCE_PULL_NO_PULL,
	PM_GPIO_CURRENT_SOURCE_PULLS_TYPE__INVALID,
};

/*! \enum pm_gpio_source_config_type
 *  \brief Source select
 */
enum pm_gpio_source_config_type
{
	PM_GPIO_SOURCE_GND,
	PM_GPIO_SOURCE_PAIRED_GPIO,
	PM_GPIO_SOURCE_SPECIAL_FUNCTION1,
	PM_GPIO_SOURCE_SPECIAL_FUNCTION2,
	PM_GPIO_SOURCE_DTEST1,
	PM_GPIO_SOURCE_DTEST2,
	PM_GPIO_SOURCE_DTEST3,
	PM_GPIO_SOURCE_DTEST4,
	PM_GPIO_SOURCE_CONFIG_TYPE__INVALID,
};

/*! \enum pm_gpio_dtest_buffer_OnOff_type
 *  \brief DTEST buffer Enable/Disable
 */
enum pm_gpio_dtest_buffer_OnOff_type
{
	PM_GPIO_DTEST_DISABLE,
	PM_GPIO_DTEST_ENABLE,
	PM_GPIO_DTEST_BUFFER_ONOFF_TYPE__INVALID,
};

/*! \enum pm_gpio_ext_pin_config_type
 *  \brief Ext_Pin configuration
 */
enum pm_gpio_ext_pin_config_type
{
	PM_GPIO_EXT_PIN_ENABLE,
	/*! Puts EXT_PIN at high Z state & disables the block */
	PM_GPIO_EXT_PIN_DISABLE,
	PM_GPIO_EXT_PIN_CONFIG_TYPE__INVALID,
};

/*! \enum pm_gpio_uart_path_type
 *  \brief UART MUX configuration
 */
enum pm_gpio_uart_path_type
{
	PM_UART_MUX_NO,
	PM_UART_MUX_1,
	PM_UART_MUX_2,
	PM_UART_MUX_3,
	PM_UART_MUX_INVALID,
};

/**
 * Enumeration for GPIO output modes
 */
enum pm_gpio_mode_select_type
{
	/* GPIO is configured as input */
	PM_GPIO_INPUT_ON,
	/* GPIO is configured as input and output */
	PM_GPIO_INPUT_OUTPUT_ON,
	/* GPIO is configured as output */
	PM_GPIO_OUTPUT_ON,
	/* Both input and output are off */
	PM_GPIO_INPUT_OUTPUT_OFF,
};
/************************** pmic gpio *******************************
 * This program is come from the SRC of radio.img }}}}}}}}}}}}}}}}}}}
 ********************************************************************/


#ifdef	CONFIG_PROC_FS
#define AUDIOGPIO_PROC_FILE		"driver/audiogpio"
static struct proc_dir_entry *audiogpio_proc_file;
static struct mutex audiogpio_mutex;
static int audiogpio_opennum = 0;

enum amplifier_state {
	AMP_OFF = 0,
	AMP_ON,
};

static enum amplifier_state speaker_amplifier = AMP_OFF;
static enum amplifier_state headphone_amplifier = AMP_OFF;

enum mic_state {
	IMIC = 0,
	EMIC,
};

static enum mic_state mic = IMIC;

static int audiogpio_proc_open(struct inode *inode, struct file *file)
{
	AUDIOGPIO_DBG("audiogpio driver: %s -- %s\n", __FILE__ ,__func__);

	mutex_lock(&audiogpio_mutex);
	audiogpio_opennum ++;
	if (audiogpio_opennum > 1) {
		AUDIOGPIO_WRN("%s: audiogpio is opened !\n", __func__);
	}
	mutex_unlock(&audiogpio_mutex);

	return 0;
}

static int audiogpio_proc_release(struct inode *inode, struct file *file)
{
	AUDIOGPIO_DBG("audiogpio driver: %s -- %s\n", __FILE__ ,__func__);

	mutex_lock(&audiogpio_mutex);
	if (audiogpio_opennum > 0) {
		audiogpio_opennum --;
	}
	mutex_unlock(&audiogpio_mutex);

	return 0;
}

static ssize_t audiogpio_proc_read(struct file *filp,
	char __user *buffer, size_t count, loff_t *offset)
{
	ssize_t len;
	char buf[512];

	len = sprintf(buf, "audiogpio is opened by %d app at the sametime\nspeaker amplifier: %s\nheadphone amplifier: %s\n"\
			   "Micphone: %s\n",
			audiogpio_opennum,
			speaker_amplifier? "ON":"OFF",
			headphone_amplifier? "ON":"OFF",
			mic? "External":"Internal");

	return simple_read_from_buffer(buffer, count, offset, buf, len);
}

static ssize_t mic_gpio_ctrl(bool output)
{
	/* set pmic gpio output, case 1 */
	uint32_t gpio_case = 0x1;

	uint32_t data = 0x0;
	/* bit[24:31] Driver Strength */
	data = 0xFF000000 & (SMIC_GPIO_DRIVER_STRENGTH << 24);
	/* bit[16:23]: GPIO Source */
	data |= 0x00FF0000 & (SMIC_GPIO_SOURCE << 16);
	/* bit[8:15]: Voltage Source */
	data |= 0X0000FF00 & (SMIC_GPIO_VOLTAGE_SOURCE << 8);
	/* bit[0:3]: GPIO Index */
	data |= 0x0000000F & (SMIC_GPIO);
	/* bit[4:7]: Output */
	data |= 0x000000F0 & (output << 4);

	return msm_proc_comm(PCOM_CUSTOMER_CMD2, &gpio_case, &data);
}

static ssize_t audiogpio_proc_write(struct file *filp,
		const char *buff, size_t len, loff_t *off)
{
	char messages[20], sep[] = ":";
	char *sz1 = NULL, *sz2 = NULL;

	AUDIOGPIO_DBG("audiogpio driver: %s -- %s\n", __FILE__ ,__func__);

	if (len > 20) {
		len = 20;
	}

	if (copy_from_user(messages, buff, len)) {
		return -EFAULT;
	}

	mutex_lock(&audiogpio_mutex);

	sz2 = messages;
	sz1 = strsep(&sz2, sep);
	if (strcmp(sz1, "SPEAKER") == 0) {
		if (strcmp(sz2, "ON") == 0) {
			speaker_amplifier = AMP_ON;
			gpio_set_value(GPIO_AUD_SPK_EN, 1);
		} else if (strcmp(sz2, "OFF") == 0) {
			speaker_amplifier = AMP_OFF;
			gpio_set_value(GPIO_AUD_SPK_EN, 0);
		} else {
			AUDIOGPIO_WRN("%s, Bad Value: %s\n", sz1, sz2);
		}
	} else if (strcmp(sz1, "HEADPHONE") == 0) {
		if (strcmp(sz2, "ON") == 0) {
			headphone_amplifier = AMP_ON;
			gpio_set_value(GPIO_AUD_HP_EN, 1);
		} else if (strcmp(sz2, "OFF") == 0) {
			headphone_amplifier = AMP_OFF;
			gpio_set_value(GPIO_AUD_HP_EN, 0);
		} else {
			AUDIOGPIO_WRN("%s, Bad Value: %s\n", sz1, sz2);
		}
	} else if (strcmp(sz1, "SELECT") == 0) {
		if (strcmp(sz2, "IMIC") == 0) {
			if (mic_gpio_ctrl(0) < 0) {
				AUDIOGPIO_WRN("%s: select imic failed!\n", __func__);
			} else {
				mic = IMIC;
			}
		} else if (strcmp(sz2, "EMIC") == 0) {
			if (mic_gpio_ctrl(1) < 0) {
				AUDIOGPIO_WRN("%s: select emic failed!\n", __func__);
			} else {
				mic = EMIC;
			}
		} else {
			AUDIOGPIO_WRN("%s, Bad Value: %s\n", sz1, sz2);
		}
	}

	mutex_unlock(&audiogpio_mutex);

	return len;
}

static const struct file_operations audiogpio_proc_ops = {
	.owner = THIS_MODULE,
	.open = audiogpio_proc_open,
	.release = audiogpio_proc_release,
	.read = audiogpio_proc_read,
	.write = audiogpio_proc_write,
};

#endif

static int __init audiogpio_init(void)
{
	AUDIOGPIO_DBG("audiogpio driver: %s -- %s\n", __FILE__ ,__func__);

	mutex_init(&(audiogpio_mutex));

	audiogpio_proc_file = create_proc_entry(AUDIOGPIO_PROC_FILE, 0666, NULL);
	if (audiogpio_proc_file)
		audiogpio_proc_file->proc_fops = &audiogpio_proc_ops;
	else
		AUDIOGPIO_ERR("proc file create failed!\n");
	
	return 0;
}

static void __exit audiogpio_exit(void)
{
	AUDIOGPIO_DBG("audiogpio driver: %s -- %s\n", __FILE__ ,__func__);

	remove_proc_entry(AUDIOGPIO_PROC_FILE, NULL);
}

module_init(audiogpio_init);
module_exit(audiogpio_exit);

MODULE_DESCRIPTION("mic-select and amp-enable gpio driver");
MODULE_LICENSE("GPLv2");
