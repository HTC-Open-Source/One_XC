/* linux/arch/arm/mach-msm/board-primodd-audio.c
 *
 * Copyright (C) 2010-2011 HTC Corporation.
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

#include <mach/gpio.h>
#include <mach/pmic.h>
#include <mach/dal.h>
#include "board-primodd.h"
#include <mach/htc_acoustic.h>
#include <mach/board_htc.h>

int primodd_enable_beats(int en)
{
	pr_aud_info("%s: %d\n", __func__, en);
	if (system_rev == 4) {
		if (en) {
			gpio_set_value(PRIMODD_GPIO_AUD_BEATS, 1);
		} else {
			gpio_set_value(PRIMODD_GPIO_AUD_BEATS, 0);
		}
		return 0;
	}
	return -1;
}

void primodd_get_acoustic_tables(struct acoustic_tables *tb)
{
	pr_aud_info("%s: system_rev %d\n", __func__, system_rev);
	if (system_rev < 4) { /* XA - XD */
		strcpy(tb->acoustic, "AudioPara_ALL.csv");
		strcpy(tb->acoustic_wb, "AudioPara4_WB.csv");
	} else if (system_rev >= 0x80) { /* A~ */
		strcpy(tb->acoustic, "AudioPara_ALL_A.csv");
		strcpy(tb->acoustic_wb, "AudioPara4_WB_A.csv");
	} else { /* XE or later */
		strcpy(tb->acoustic, "AudioPara_ALLXE.csv");
		strcpy(tb->acoustic_wb, "AudioPara4_WBXE.csv");
	}
}

int primodd_set_beats_config(void)
{
	if (system_rev < 4 || system_rev >= 80)
		return 1;
	else
		return 0;
}

static struct acoustic_ops acoustic = {
	.enable_beats = primodd_enable_beats,
	.get_acoustic_tables = primodd_get_acoustic_tables,
	.set_beats_config = primodd_set_beats_config
};

void __init primodd_audio_init(void)
{
	gpio_request(PRIMODD_GPIO_AUD_BEATS, "aud_beats_en");
	acoustic_register_ops(&acoustic);
	if (system_rev == 4) {
		mdelay(1);
		gpio_set_value(PRIMODD_GPIO_AUD_BEATS, 0);
	}
}
