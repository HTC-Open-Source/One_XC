/* Copyright (c) 2012,HTC. All rights reserved.
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License version 2 and
 * only version 2 as published by the Free Software Foundation.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 */
#include <linux/kernel.h>
#include <linux/init.h>
#include <linux/gpio_event.h>
#include <asm/mach-types.h>
#include <asm/mach/arch.h>
#include <mach/system.h>
#include <mach/board.h>
#include <mach/msm_iomap.h>
#include <linux/platform_device.h>
#include <linux/io.h>
#include <linux/gpio.h>

#include "gpio_hw.h"

static void htc_set_gpio_val(int pin,char val)
{
	if(pin<4)
	return;
	if(pin<16)
	{
		if(val)
			__raw_writel(__raw_readl(MSM_GPIO_OUT_0)|BIT(pin),MSM_GPIO_OUT_0);
		else
			__raw_writel(__raw_readl(MSM_GPIO_OUT_0)&(~(BIT(pin))),MSM_GPIO_OUT_0);
		__raw_writel(__raw_readl(MSM_GPIO_OE_0)|BIT(pin),MSM_GPIO_OE_0);
	}
	if(pin<43)
	{
		pin=pin-16;
		if(val)
			__raw_writel(__raw_readl(MSM_GPIO_OUT_1)|BIT(pin),MSM_GPIO_OUT_1);
		else
			__raw_writel(__raw_readl(MSM_GPIO_OUT_1)&(~(BIT(pin))),MSM_GPIO_OUT_1);
		__raw_writel(__raw_readl(MSM_GPIO_OE_1)|BIT(pin),MSM_GPIO_OE_1);
	}
	if(pin<68)
	{
		pin=pin-43;
		if(val)
			__raw_writel(__raw_readl(MSM_GPIO_OUT_2)|BIT(pin),MSM_GPIO_OUT_2);
		else
			__raw_writel(__raw_readl(MSM_GPIO_OUT_2)&(~(BIT(pin))),MSM_GPIO_OUT_2);
		__raw_writel(__raw_readl(MSM_GPIO_OE_2)|BIT(pin),MSM_GPIO_OE_2);
	}
	if(pin<95)
	{
		pin=pin-68;
			if(val)
			__raw_writel(__raw_readl(MSM_GPIO_OUT_3)|BIT(pin),MSM_GPIO_OUT_3);
		else
			__raw_writel(__raw_readl(MSM_GPIO_OUT_3)&(~(BIT(pin))),MSM_GPIO_OUT_3);
		__raw_writel(__raw_readl(MSM_GPIO_OE_3)|BIT(pin),MSM_GPIO_OE_3);
	}
	if(pin<107)
	{
		pin=pin-95;	
			if(val)
			__raw_writel(__raw_readl(MSM_GPIO_OUT_4)|BIT(pin),MSM_GPIO_OUT_4);
		else
			__raw_writel(__raw_readl(MSM_GPIO_OUT_4)&(~(BIT(pin))),MSM_GPIO_OUT_4);
		__raw_writel(__raw_readl(MSM_GPIO_OE_4)|BIT(pin),MSM_GPIO_OE_4);
	}
	if(pin<132)
	{
		pin=pin-107;
		if(val)
			__raw_writel(__raw_readl(MSM_GPIO_OUT_5)|BIT(pin),MSM_GPIO_OUT_5);
		else
			__raw_writel(__raw_readl(MSM_GPIO_OUT_5)&(~(BIT(pin))),MSM_GPIO_OUT_5);
		__raw_writel(__raw_readl(MSM_GPIO_OE_5)|BIT(pin),MSM_GPIO_OE_5);
	}

}
static void recof_gpio_tlmm4suspend(void)
{
	unsigned pin;
	unsigned pin_recfg_tlmm[] = {
	GPIO_CFG(40, 0, GPIO_CFG_OUTPUT, GPIO_CFG_NO_PULL, GPIO_CFG_2MA),
	GPIO_CFG(71, 0, GPIO_CFG_OUTPUT, GPIO_CFG_NO_PULL, GPIO_CFG_2MA),
	GPIO_CFG(112, 0, GPIO_CFG_OUTPUT, GPIO_CFG_NO_PULL, GPIO_CFG_2MA),
	GPIO_CFG(117, 0, GPIO_CFG_OUTPUT, GPIO_CFG_NO_PULL, GPIO_CFG_2MA),
	GPIO_CFG(121, 0, GPIO_CFG_OUTPUT, GPIO_CFG_NO_PULL, GPIO_CFG_2MA),

	};
	for (pin = 0; pin < ARRAY_SIZE(pin_recfg_tlmm);pin++) {
			 gpio_tlmm_config(
					pin_recfg_tlmm[pin],
					GPIO_CFG_ENABLE
					);
	}
}
static int recof_gpio_suspend(struct platform_device *platdev, pm_message_t state)
{
	unsigned int i;
	char recfg_gpios[][2]={
		{40,0},
		{71,0,},
		{112,0,},
		{117,0,},
		{121,0,},
	};
	printk("[PM]recof_gpio_suspend\n");
	recof_gpio_tlmm4suspend();
	for(i=0;i<(sizeof(recfg_gpios)/sizeof(recfg_gpios[0]));i++)
	htc_set_gpio_val(recfg_gpios[i][0],recfg_gpios[i][1]);
	return 0;
}
static int gpiofix_probe(struct platform_device *pdev)
{

	printk("[PM]gpiofix_probe\n");
	return 0;
}
static struct platform_driver gpio_fix4suspend = {
	.suspend = recof_gpio_suspend,
//	.resume = gps_resume,
	.probe = gpiofix_probe,
	.driver	= {
		.name	= "gpio_fix4suspend",
		.owner	= THIS_MODULE,
	},
};

static int __init recof_gpio_init(void)
{

	printk("[PM]recof_gpio_init\n");
	platform_driver_register(&gpio_fix4suspend);
	return 0;

}
module_init(recof_gpio_init);

