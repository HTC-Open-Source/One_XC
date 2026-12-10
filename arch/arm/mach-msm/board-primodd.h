/* linux/arch/arm/mach-msm/board-pico.h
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
*/

#ifndef __ARCH_ARM_MACH_MSM_BOARD_PRIMODD_H
#define __ARCH_ARM_MACH_MSM_BOARD_PRIMODD_H

#include <mach/board.h>

#define MSM_MEM_BASE		    0x10000000
#define MSM_MEM_SIZE		    0x20000000

#define MSM_LINUX_BASE_OFFSET	0x03000000
#define MSM_MM_HEAP_SIZE	    0x02A00000 /* SF & ADSP dynamically allocate from kernel */

#define MSM_LINUX_BASE          (MSM_MEM_BASE + MSM_LINUX_BASE_OFFSET) /* 2MB alignment */
#define MSM_LINUX_SIZE          (MSM_MEM_SIZE - MSM_LINUX_BASE_OFFSET - MSM_FB_SIZE)

#define MSM_RAM_CONSOLE_BASE    0x12F00000
#define MSM_RAM_CONSOLE_SIZE    0x00100000

#define MSM_PMEM_ADSP2_BASE     0x2D833000
#define MSM_PMEM_ADSP2_SIZE     0x00234000

#define MSM_PMEM_ADSP_BASE      0x2D600000
#define MSM_PMEM_ADSP_SIZE      0x00D00000

#define MSM_PMEM_MDP_BASE       0x2E300000
#define MSM_PMEM_MDP_SIZE       0x01800000

#define MSM_FB_BASE             0x2FB00000
#define MSM_FB_SIZE             0x00500000

#define PMEM_KERNEL_EBI1_SIZE   0x3A000
#define MSM_PMEM_AUDIO_SIZE     0x5B000

#define PRIMODD_GPIO_TO_INT(x)           (x+64) /* from gpio_to_irq */

#define PRIMODD_GPIO_USB_ID         (42)
#define PRIMODD_POWER_KEY                (37)
#define PRIMODD_GPIO_PS_HOLD         (25)
#define PRIMODD_GPIO_WIFI_IRQ            (29)
/*#define PRIMODD_GPIO_RESET_BTN_N         (36)*/
#define PRIMODD_GPIO_SDMC_CD_N           (38)
#define PRIMODD_GPIO_BMA250_INT            (39)
#define PRIMODD_GPIO_CHG_INT		(40)
#define PRIMODD_GPIO_VOL_DOWN_XB         (48)
#define PRIMODD_GPIO_VOL_DOWN            (48)

/* Camera I2C */
#define PRIMODD_GPIO_CAMERA_SCL		  (60)
#define PRIMODD_GPIO_CAMERA_SDA		  (61)

/* WLAN SD data */
#define PRIMODD_GPIO_SD_D3               (64)
#define PRIMODD_GPIO_SD_D2               (65)
#define PRIMODD_GPIO_SD_D1               (66)
#define PRIMODD_GPIO_SD_D0               (67)
#define PRIMODD_GPIO_SD_CMD              (63)
#define PRIMODD_GPIO_SD_CLK_0            (62)

/* I2C */
#define PRIMODD_GPIO_I2C_SCL             (131)
#define PRIMODD_GPIO_I2C_SDA             (132)

/* MicroSD */
#define PRIMODD_GPIO_SDMC_CLK_1          (56)
#define PRIMODD_GPIO_SDMC_CMD            (55)
#define PRIMODD_GPIO_SDMC_D3             (51)
#define PRIMODD_GPIO_SDMC_D2             (52)
#define PRIMODD_GPIO_SDMC_D1             (53)
#define PRIMODD_GPIO_SDMC_D0             (54)

/* BT PCM */
#define PRIMODD_GPIO_AUD_PCM_DO          (68)
#define PRIMODD_GPIO_AUD_PCM_DI          (69)
#define PRIMODD_GPIO_AUD_PCM_SYNC        (70)
#define PRIMODD_GPIO_AUD_PCM_CLK         (71)

/* Audio GPIO for beats for XE board*/
#define PRIMODD_GPIO_AUD_BEATS           (111)

/*#define PRIMODD_GPIO_UP_RESET_N          (76)*/
/*#define PRIMODD_GPIO_FLASHLIGHT          (85)*/
#define PRIMODD_GPIO_UART3_RX            (86)
#define PRIMODD_GPIO_UART3_TX            (87)
#define PRIMODD_GPIO_VOL_UP              (41)
/*#define PRIMODD_GPIO_LS_EN               (93)*/
//HTC_WIFI_START
#define PRIMODD_GPIO_WIFI_SHUTDOWN_N       (13)
//HTC_WIFI_END
/*#define PRIMODD_GPIO_V_USBPHY_3V3_EN     (109)*/
/*#define PRIMODD_GPIO_VIBRATOR_ON         (116)*/

/* Compass  */
#define PRIMODD_GPIO_GSENSORS_INT         (39)
#define PRIMODD_LAYOUTS			{ \
		{ {  0, -1, 0}, { -1,  0, 0}, {0, 0, -1} }, \
		{ {  0, -1, 0}, { -1,  0, 0}, {0, 0,  1} }, \
		{ { -1,  0, 0}, {  0,  1, 0}, {0, 0, -1} }, \
		{ {  1,  0, 0}, {  0,  0, 1}, {0, 1,  0} }  \
					}

/* Proximity Sensor */
#define PRIMODD_GPIO_PROXIMITY_INT       (36)

/* BT */
#define PRIMODD_GPIO_BT_UART1_RTS        (43)
#define PRIMODD_GPIO_BT_UART1_CTS        (44)
#define PRIMODD_GPIO_BT_UART1_RX         (45)
#define PRIMODD_GPIO_BT_UART1_TX         (46)
#define PRIMODD_GPIO_BT_RESET_N          (90)
#define PRIMODD_GPIO_BT_HOST_WAKE        (112)
#define PRIMODD_GPIO_BT_CHIP_WAKE        (122)
#if 1 //HTC_CSP_START  Add by evan.xu@2012-01-04
#define PRIMODD_GPIO_BT_SD_N             (23)
#define PRIMODD_GPIO_WIFI_BT_FAST_CLK_EN	(11)
#endif

/* IMC */
#define PRIMODD_GPIO_XMM_RESET                 (12)
#define PRIMODD_GPIO_XMM_USB_SEL               (14)
#define PRIMODD_GPIO_XMM_PWR_ONOFF             (68)
#define PRIMODD_GPIO_XMM_PWR_EN                (98)
#define PRIMODD_GPIO_XMM_AP_WAKE               (17)
#define PRIMODD_GPIO_AP_XMM_WAKE               (116)
#define PRIMODD_GPIO_XMM_AP_FATAL              (83)
#define PRIMODD_GPIO_AP_XMM_FATAL              (82)
#define PRIMODD_GPIO_XMM_AP_STATUS             (130)
#define PRIMODD_GPIO_AP_XMM_STATUS             (119)

/* Touch Panel */
#define PRIMODD_GPIO_TP_ATT_N            (18)
#define PRIMODD_V_TP_3V3_EN              (31)
#define PRIMODD_LCD_RSTz		        (118)
#define PRIMODD_GPIO_TP_RST_N            (120)

/* Accessory */
#define PRIMODD_GPIO_AUD_UART_OEz	(7)
#define PRIMODD_GPIO_AUD_UART_SW	(31)
#define PRIMODD_GPIO_AUD_HP_DET		(27)
#define PRIMODD_GPIO_AUD_REMO_PRES		(114)

/*Camera AF VCM POWER*/
#define PRIMODD_GPIO_VCM_PD              (126)
#define PRIMODD_GPIO_CAM_RST_N           (125)

/*Display*/
#define PRIMODD_GPIO_LCD_ID0             (34)
#define PRIMODD_GPIO_LCD_ID1             (35)
#define PRIMODD_GPIO_MDDI_TE             (97)
#define PRIMODD_GPIO_LCD_RST_N           (118)
#define PRIMODD_GPIO_LCM_1v8_EN             (5)
#define PRIMODD_GPIO_LCM_3v_EN             (6)

/* Flashlight */
#define PRIMODD_GPIO_FLASHLIGHT_RESET		(30)
#define PRIMODD_GPIO_FLASHLIGHT_STRB0		(26)
#define PRIMODD_GPIO_FLASHLIGHT_STRB1		(115)

int __init primodd_init_keypad(void);
int primodd_init_mmc(unsigned int sys_rev);
int __init primodd_init_panel(void);
int __init primodd_wifi_init(void);
void __init primodd_audio_init(void);

extern int msm_add_sdcc(unsigned int controller, struct mmc_platform_data *plat);
extern int panel_type;
#endif /* GUARD */

