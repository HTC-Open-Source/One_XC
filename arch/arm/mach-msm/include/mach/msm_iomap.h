/*
 * Copyright (C) 2007 Google, Inc.
 * Copyright (c) 2008-2011, Code Aurora Forum. All rights reserved.
 * Author: Brian Swetland <swetland@google.com>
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
 *
 * The MSM peripherals are spread all over across 768MB of physical
 * space, which makes just having a simple IO_ADDRESS macro to slide
 * them into the right virtual location rough.  Instead, we will
 * provide a master phys->virt mapping for peripherals here.
 *
 */

#ifndef __ASM_ARCH_MSM_IOMAP_H
#define __ASM_ARCH_MSM_IOMAP_H

#include <asm/sizes.h>



#ifdef __ASSEMBLY__
#define IOMEM(x)	x
#else
#define IOMEM(x)	((void __force __iomem *)(x))
#endif

#define MSM_DEBUG_UART_SIZE	SZ_4K

#if defined(CONFIG_ARCH_MSM8960) || defined(CONFIG_ARCH_APQ8064) || \
	defined(CONFIG_ARCH_MSM8930) || defined(CONFIG_ARCH_MSM9615) || \
	defined(CONFIG_ARCH_MSMCOPPER)


#define MSM_TMR_BASE		IOMEM(0xFE000000)	
#define MSM_TMR0_BASE		IOMEM(0xFE001000)	
#define MSM_QGIC_DIST_BASE	IOMEM(0xFE002000)	
#define MSM_QGIC_CPU_BASE	IOMEM(0xFE003000)	
#define MSM_TCSR_BASE		IOMEM(0xFE004000)	
#define MSM_APCS_GCC_BASE	IOMEM(0xFE006000)	
#define MSM_SAW_L2_BASE		IOMEM(0xFE007000)	
#define MSM_SAW0_BASE		IOMEM(0xFE008000)	
#define MSM_SAW1_BASE		IOMEM(0xFE009000)	
#define MSM_IMEM_BASE		IOMEM(0xFE00A000)	
#define MSM_ACC0_BASE		IOMEM(0xFE00B000)	
#define MSM_ACC1_BASE		IOMEM(0xFE00C000)	
#define MSM_ACC2_BASE		IOMEM(0xFE00D000)	
#define MSM_ACC3_BASE		IOMEM(0xFE00E000)	
#define MSM_CLK_CTL_BASE	IOMEM(0xFE010000)	
#define MSM_MMSS_CLK_CTL_BASE	IOMEM(0xFE014000)	
#define MSM_LPASS_CLK_CTL_BASE	IOMEM(0xFE015000)	
#define MSM_HFPLL_BASE		IOMEM(0xFE016000)	
#define MSM_TLMM_BASE		IOMEM(0xFE017000)	
#define MSM_SHARED_RAM_BASE	IOMEM(0xFE300000)	
#define MSM_SIC_NON_SECURE_BASE	IOMEM(0xFE600000)	
#define MSM_HDMI_BASE		IOMEM(0xFE800000)	
#define MSM_RPM_BASE		IOMEM(0xFE801000)	
#define MSM_RPM_MPM_BASE	IOMEM(0xFE807000)	
#define MSM_QFPROM_BASE		IOMEM(0xFE700000)	
#define MSM_L2CC_BASE		IOMEM(0xFE701000)	
#define MSM_APCS_GLB_BASE	IOMEM(0xFE702000)	
#define MSM_KERNEL_FOOTPRINT_BASE		IOMEM(0xFE703000)	
#define MSM_KALLSYMS_SAVE_BASE	IOMEM(0xFE704000)	

#if defined(CONFIG_ARCH_MSM9615)
#define MSM_SHARED_RAM_SIZE	SZ_1M
#else
#define MSM_SHARED_RAM_SIZE	SZ_2M
#endif

#include "msm_iomap-8960.h"
#include "msm_iomap-8930.h"
#include "msm_iomap-8064.h"
#include "msm_iomap-9615.h"
#include "msm_iomap-copper.h"

#else


#if defined(CONFIG_ARCH_MSM7X30)
#include "msm_iomap-7x30.h"
#elif defined(CONFIG_ARCH_QSD8X50)
#include "msm_iomap-8x50.h"
#elif defined(CONFIG_ARCH_MSM8X60)
#include "msm_iomap-8x60.h"
#elif defined(CONFIG_ARCH_FSM9XXX)
#include "msm_iomap-fsm9xxx.h"
#else
#include "msm_iomap-7xxx.h"
#endif

#if defined(CONFIG_DEBUG_MSM_UART1)
#define MSM_DEBUG_UART_BASE	0xFB000000
#define MSM_DEBUG_UART_PHYS	MSM_UART1_PHYS
#elif defined(CONFIG_DEBUG_MSM_UART2)
#define MSM_DEBUG_UART_BASE	0xFB000000
#define MSM_DEBUG_UART_PHYS	MSM_UART2_PHYS
#elif defined(CONFIG_DEBUG_MSM_UART3)
#define MSM_DEBUG_UART_BASE	0xFB000000
#define MSM_DEBUG_UART_PHYS	MSM_UART3_PHYS
#endif

#endif

#endif
