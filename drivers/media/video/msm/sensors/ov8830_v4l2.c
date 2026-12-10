#include "msm_sensor.h"

#ifdef CONFIG_RAWCHIP
#include "rawchip/rawchip.h"
#endif

#define SENSOR_NAME "ov8830"
#define PLATFORM_DRIVER_NAME "msm_camera_ov8830"
#define ov8830_obj ov8830_##obj

#if 0
#define OV8830_REG_READ_MODE 0x0101
#define OV8830_READ_NORMAL_MODE 0x0000	/* without mirror/flip */
#define OV8830_READ_MIRROR 0x0001			/* with mirror */
#define OV8830_READ_FLIP 0x0002			/* with flip */
#define OV8830_READ_MIRROR_FLIP 0x0003	/* with mirror/flip */
#endif

#define DEFAULT_VCM_MAX 73
#define DEFAULT_VCM_MED 35
#define DEFAULT_VCM_MIN 8


DEFINE_MUTEX(ov8830_mut);
static struct msm_sensor_ctrl_t ov8830_s_ctrl;

static struct msm_camera_i2c_reg_conf ov8830_start_settings[] = {
	{0x0100, 0x01},
};

static struct msm_camera_i2c_reg_conf ov8830_stop_settings[] = {
	{0x0100, 0x00},
};

#if 0 /*check with optical*/
static struct msm_camera_i2c_reg_conf ov8830_groupon_settings[] = {
	{0x3208, 0x00},
};

static struct msm_camera_i2c_reg_conf ov8830_groupoff_settings[] = {
	{0x3208, 0x10},
	{0x3208, 0xA0},
};
#endif

#if 0
static struct msm_camera_i2c_reg_conf ov8830_mipi_settings[] = {
/*	{0x0101, 0x00},*/
	{0x3065, 0x35},
	{0x310E, 0x00},
	{0x3098, 0xAB},
	{0x30C7, 0x0A},
	{0x309A, 0x01},
	{0x310D, 0xC6},
	{0x30C3, 0x40},
	{0x30BB, 0x02},
	{0x30BC, 0x38},
	{0x30BD, 0x40},
	{0x3110, 0x70},
	{0x3111, 0x80},
	{0x3112, 0x7B},
	{0x3113, 0xC0},
	{0x30C7, 0x1A},
};

static struct msm_camera_i2c_reg_conf ov8830_pll_settings[] = {
	{0x0305, 0x04},/*pre_pll_clk_div = 4*/
	{0x0306, 0x00},/*pll_multiplier*/
	{0x0307, 0x98},/*pll_multiplier  = 152*/
	{0x0303, 0x01},/*vt_sys_clk_div = 1*/
	{0x0301, 0x05},/*vt_pix_clk_div = 5*/
	{0x030B, 0x01},/*op_sys_clk_div = 1*/
	{0x0309, 0x05},/*op_pix_clk_div = 5*/
	{0x30CC, 0xE0},/*DPHY_band_ctrl 870 MHz ~ 950 MHz*/
	{0x31A1, 0x5A},
};
#endif
/* sync from ov8830_reg.c : ov8830_qtr_settings_array_mipi */
static struct msm_camera_i2c_reg_conf ov8830_prev_settings[] = {
/*sync rider , vigor QTR size preview*/
	 {0x0100, 0x00},  /*stream off*/
	
		{0x0100, 0x00},/*for delay start*/
	  {0x0100, 0x00},
	  {0x0100, 0x00},
	  {0x0100, 0x00},
	  {0x0100, 0x00},
	
		{0x0100, 0x00},
		{0x0100, 0x00},
		{0x0100, 0x00},
		{0x0100, 0x00},
		{0x0100, 0x00},
		{0x0100, 0x00},
		{0x0100, 0x00},
		{0x0100, 0x00},
		{0x0100, 0x00},
		{0x0100, 0x00},
		{0x0100, 0x00},
		{0x0100, 0x00},
		{0x0100, 0x00},
		{0x0100, 0x00},
		{0x0100, 0x00},  /*for delay end*/
	
	  {0x3011, 0x21},
	  {0x3015, 0xc8},
	  {0x3090, 0x02},
	  {0x3091, 0x12},
	  {0x30b3, 0x4b},
	  {0x30b4, 0x03},
	  {0x3660, 0x80},
	  {0x3708, 0xe4},
	  {0x3800, 0x00},
	  {0x3801, 0x00},
	  {0x3802, 0x00},
	  {0x3803, 0x00},
	  {0x3804, 0x0c},
	  {0x3805, 0xdf},
	  {0x3806, 0x09},
	  {0x3807, 0xaf},
	  {0x3808, 0x06},
	  {0x3809, 0x68},
	  {0x380a, 0x04},
	  {0x380b, 0xd0},
	  {0x380c, 0x0e},
	  {0x380d, 0x18},
	  {0x380e, 0x04},
	  {0x380f, 0xf4},
	  {0x3810, 0x00},
	  {0x3811, 0x04},
	  {0x3812, 0x00},
	  {0x3813, 0x04},
	  {0x3814, 0x31},
	  {0x3815, 0x31},
		{0x3820, 0x11},  /*0x11  0x53*/
		{0x3821, 0x0f},  /*0x0f  0x09*/
	  {0x3a04, 0x04},
	  {0x3a05, 0xc9},
	  {0x4058, 0x01},
	  {0x4512, 0x00},
	  {0x4837, 0x0d},
	  {0x350b, 0x33},
#if 0 /* move stream on to sensor_setting*/
		{0x0100, 0x01}, /*stream on by easter 20110530*/
#endif

};

/* sync from ov8830_reg.c : ov8830_video_settings_array_mipi */
static struct msm_camera_i2c_reg_conf ov8830_video_settings[] = {
#if 0 /*for 4 lanes to 2 lanes*/
/*
;-----------------------------------------
; Video size: 3088x1736, 912Mbps
; 3088x1736_30fps_2lane key setting
; System Clock 192MHz
; MIPI Clock 900Mbpe
; FPS		:30
; HTS		:3608
; VTS		:1772
; Tline 	:18.791us
; Max exp line	:1764
;------------------------------------------
*/
	{0x3011,0x21},
	{0x3015,0xc8},
	{0x3090,0x02},
	{0x3091,0x20},
	{0x3092,0x01},
	{0x30b3,0x4b},
	{0x30b4,0x02},
	{0x3660,0x80},
	{0x3708,0xe4},
	{0x3800,0x00},
	{0x3801,0x64},
	{0x3802,0x01},
	{0x3803,0x70},
	{0x3804,0x0C},
	{0x3805,0x7B},
	{0x3806,0x08},
	{0x3807,0x3F},
	{0x3808,0x0C},
	{0x3809,0x10},
	{0x380A,0x06},
	{0x380B,0xC8},
	{0x380C,0x0E},
	{0x380D,0x18},
	{0x380E,0x06},
	{0x380F,0xEC},
	{0x3810,0x00},
	{0x3811,0x04},
	{0x3812,0x00},
	{0x3813,0x04},
	{0x3814,0x11},
	{0x3815,0x11},
	{0x3820,0x10},
	{0x3821,0x0e},
	{0x3a04,0x09},
	{0x3a05,0xa9},
	{0x4058,0x00},
	{0x4512,0x01},
	{0x4837,0x09},
	{0x350b,0x35},
#else  /*sync rider , vigor*/
{0x0100, 0x00},/*stream off*/

	{0x0100, 0x00},/*for delay start easter 20110530*/
  {0x0100, 0x00},
  {0x0100, 0x00},
  {0x0100, 0x00},
  {0x0100, 0x00},

	{0x0100, 0x00},
	{0x0100, 0x00},
	{0x0100, 0x00},
	{0x0100, 0x00},
	{0x0100, 0x00},
	{0x0100, 0x00},
	{0x0100, 0x00},
	{0x0100, 0x00},
	{0x0100, 0x00},
	{0x0100, 0x00},
	{0x0100, 0x00},
	{0x0100, 0x00},
	{0x0100, 0x00},
	{0x0100, 0x00},
	{0x0100, 0x00},  /*for delay end easter 20110530*/

	{0x3011, 0x21},
	{0x3015, 0xc8},
	{0x3090, 0x02},
	{0x3091, 0x11},  /*0x12*/
	{0x30b3, 0x4b},  /*0x50*/
	{0x30b4, 0x02},  /*0x02*/
	{0x3660, 0x80},
	{0x3708, 0xe4},

	{0x3092, 0x00},
	{0x30b6, 0x01},

	{0x3800, 0x00},
	{0x3801, 0x0c},
	{0x3802, 0x01},
	{0x3803, 0x40},
	{0x3804, 0x0c},
	{0x3805, 0xd3},
	{0x3806, 0x08},
	{0x3807, 0x73},
	{0x3808, 0x0c},
	{0x3809, 0x10},
	{0x380a, 0x06},
	{0x380b, 0xc8},
	{0x380c, 0x0e},
	{0x380d, 0x18},
	{0x380e, 0x07},
	{0x380f, 0x5d}, /*0xcc*/
	{0x3810, 0x00},
	{0x3811, 0x04},
	{0x3812, 0x00},
	{0x3813, 0x04},
	{0x3814, 0x11},
	{0x3815, 0x11},
	{0x3820, 0x10},  /*0x52*/
	{0x3821, 0x0e},  /*0x08*/
	{0x3a04, 0x07},
	{0x3a05, 0x49},
	{0x4058, 0x00},
	{0x4512, 0x01},
	{0x4837, 0x09},  /*0x08*/
	{0x350b, 0x37},
#if 0 /* move stream on to sensor_setting*/
	{0x0100, 0x01},/*stream on by easter 20110530*/
#endif

#endif
};

/* sync from ov8830_reg.c : ov8830_fast_video_settings_array_mipi */
static struct msm_camera_i2c_reg_conf ov8830_fast_video_settings[] = {
#if 0 /*for 4 lanes to 2 lanes*/
/*
;---------------------------------------------
;Fast video: 1640x510, 912Mbps
; 1640x510_BIN_120fps_2lane scale key setting
; System Clock 240MHz
; MIPI Clock 972Mbpe
; FPS		:120
; HTS		:3608
; VTS		:554
; Tline 	:15.03us
; Max exp line	:546
;---------------------------------------------
*/
	{0x3011,0x21},
	{0x3015,0xc8},
	{0x3090,0x02},
	{0x3091,0x28},
	{0x3092,0x01},
	{0x30b3,0x4b},
	{0x30b4,0x02},
	{0x3660,0x80},
	{0x3708,0xe4},
	{0x3800,0x00},
	{0x3801,0x00},
	{0x3802,0x02},
	{0x3803,0xD2},
	{0x3804,0x0C},
	{0x3805,0xDF},
	{0x3806,0x06},
	{0x3807,0xDD},
	{0x3808,0x06},
	{0x3809,0x68},
	{0x380A,0x01},
	{0x380B,0xFE},
	{0x380C,0x0E},
	{0x380D,0x18},
	{0x380E,0x02},
	{0x380F,0x2a},
	{0x3810,0x00},
	{0x3811,0x04},
	{0x3812,0x00},
	{0x3813,0x04},
	{0x3814,0x31},
	{0x3815,0x31},
	{0x3820,0x10},
	{0x3821,0x0e},
	{0x3a04,0x04},
	{0x3a05,0xc9},
	{0x4058,0x01},
	{0x4512,0x00},
	{0x4837,0x08},
	{0x350b,0x33},
#else /*sync rider , vigor*/
	  {0x0100, 0x00},/*stream off*/
	  {0x3011, 0x21},
	  {0x3015, 0xc8},
	  {0x3090, 0x02},
	  {0x3091, 0x12},
	  {0x30b3, 0x51},
	  {0x30b4, 0x03},
	  {0x3660, 0x80},
	  {0x3708, 0xe4},
	  {0x3092, 0x00},
	  {0x3800, 0x00},
	  {0x3801, 0x00},
	  {0x3802, 0x01},
	  {0x3803, 0x18},
	  {0x3804, 0x0c},
	  {0x3805, 0xdf},
	  {0x3806, 0x08},
	  {0x3807, 0x77},
	  {0x3808, 0x06},
	  {0x3809, 0x68},
	  {0x380a, 0x03},
	  {0x380b, 0x94},
	  {0x380c, 0x0e},
	  {0x380d, 0x18},
	  {0x380e, 0x03},
	  {0x380f, 0xe6},
	  {0x3810, 0x00},
	  {0x3811, 0x04},
	  {0x3812, 0x00},
	  {0x3813, 0x04},
	  {0x3814, 0x31},
	  {0x3815, 0x31},
	  {0x3820, 0x11},	/*V-flip*/
	  {0x3821, 0x0f},	/*no H-mirror*/
	  {0x3a04, 0x04},
	  {0x3a05, 0xc9},
	  {0x4058, 0x01},
	  {0x4512, 0x00},
	  {0x4837, 0x10},
	  {0x350b, 0x33},
#if 0 /* move stream on to sensor_setting*/
	  {0x0100, 0x01},/*stream on*/
#endif

#endif
};

/* sync from ov8830_reg.c : ov8830_full_settings_array_mipi */
/* full size : 3264x2448_22fps_2lane */
static struct msm_camera_i2c_reg_conf ov8830_snap_settings[] = {
#if 0 /*for 4 lanes -> 2 lanes */
/*
;----------------------------------------------
;Full size: 3264x2448, 912Mbps
; 3264x2448_22fps_2lane key setting key setting
; System Clock 198MHz
; MIPI Clock 921Mbpe
; FPS		:22
; HTS		:3608
; VTS		:2494
; Tline 	:18.2222us
; Max exp line	:2486
;---------------------------------------------
*/
	{0x3011,0x21},
	{0x3015,0xc8},
	{0x3090,0x02},
	{0x3091,0x21},
	{0x3092,0x01},
	{0x30b3,0x4d},
	{0x30b4,0x02},
	{0x3660,0x80},
	{0x3708,0xe4},
	{0x3800,0x00}, // x addr start H byte
	{0x3801,0x0c}, // x addr start L byte
	{0x3802,0x00}, // y addr start H byte
	{0x3803,0x0c}, // y addr start L byte
	{0x3804,0x0c}, // x addr end H byte
	{0x3805,0xd3}, // x addr end L byte
	{0x3806,0x09}, // y addr end H byte
	{0x3807,0xa3}, // y addr end L byte
	{0x3808,0x0c},
	{0x3809,0xc0},
	{0x380a,0x09},
	{0x380b,0x90},
	{0x380c,0x0e},
	{0x380d,0x18},
	{0x380e,0x09},
	{0x380f,0xbe},
	{0x3810,0x00},
	{0x3811,0x04},
	{0x3812,0x00},
	{0x3813,0x04},
	{0x3814,0x11},
	{0x3815,0x11},
	{0x3820,0x10},
	{0x3821,0x0e},
	{0x3a04,0x09},
	{0x3a05,0xa9},
	{0x4058,0x00},
	{0x4512,0x01},
	{0x4837,0x08},
	{0x350b,0x35},
#else  /*sync 8x60 vigor, rider*/

 #if 0
 {0x0100, 0x00},/*stream off by easter 20110530*/

  {0x0100, 0x00},/*for delay start*/
  {0x0100, 0x00},
  {0x0100, 0x00},
  {0x0100, 0x00},

  {0x0100, 0x00},
  {0x0100, 0x00},
  {0x0100, 0x00},
  {0x0100, 0x00},
  {0x0100, 0x00},
  {0x0100, 0x00},
  {0x0100, 0x00},
  {0x0100, 0x00},
  {0x0100, 0x00},
  {0x0100, 0x00},
  {0x0100, 0x00},
  {0x0100, 0x00},
  {0x0100, 0x00},
  {0x0100, 0x00},
  {0x0100, 0x00}, /*for delay end*/
#endif
  {0x3011, 0x21},
  {0x3015, 0xc8},
  {0x3090, 0x02},/*;modify for 21.1955fps 2011/05/06*/
  {0x3091, 0x10},/*;modify for 21.1955fps 2011/05/06*/
  {0x30b3, 0x4c},// 912 MHz //{0x30b3, 0x4b},/*;modify for 900Mbps/lane 2011/05/06*/
  {0x30b4, 0x02},/*;modify for 900Mbps/lane 2011/05/06*/
  {0x3500, 0x00},/*ov init_setting from FAE 20110530*/
  {0x3501, 0xa6},/*ov init_setting from FAE 20110530*/
  {0x3502, 0x40},/*ov init_setting from FAE 20110530*/
  {0x3660, 0x80},
  {0x3708, 0xe4},
  {0x3800, 0x00},
  {0x3801, 0x04},
  {0x3802, 0x00},
  {0x3803, 0x04},
  {0x3804, 0x0c},
  {0x3805, 0xdb},
  {0x3806, 0x09},
  {0x3807, 0xab},
  {0x3808, 0x0c},
  {0x3809, 0xd0},
  {0x380a, 0x09},
  {0x380b, 0xa0},
  {0x380c, 0x0e},
  {0x380d, 0x18},
  {0x380e, 0x09},/*ov 8M_setting from FAE 20110530*/
  {0x380f, 0xc4},/*ov 8M_setting from FAE 20110530*/
  {0x3810, 0x00},
  {0x3811, 0x04},
  {0x3812, 0x00},
  {0x3813, 0x04},
  {0x3814, 0x11},
  {0x3815, 0x11},
  {0x3820, 0x10},/*ov 8M_setting from FAE 20110530  0x52*/
  {0x3821, 0x0e},/*ov 8M_setting from FAE 20110530  0x08*/
  {0x3a04, 0x09},
  {0x3a05, 0xa9},
  {0x4058, 0x00},
  {0x4512, 0x01},
  {0x4837, 0x09},/*ov 8M_setting from FAE 20110530*/
  {0x350b, 0x35},/*ov 8M_setting from FAE 20110530*/
#if 0 /* move stream on to sensor_setting*/
  {0x0100, 0x01},/*stream on by easter 20110530*/
#endif

#endif
};

static struct msm_camera_i2c_reg_conf ov8830_night_settings[] = {
  {0x3011, 0x21},
  {0x3015, 0xc8},
  {0x3090, 0x02},/*;modify for 21.1955fps 2011/05/06*/
  {0x3091, 0x10},/*;modify for 21.1955fps 2011/05/06*/
  {0x30b3, 0x4c},// 912 MHz //{0x30b3, 0x4b},/*;modify for 900Mbps/lane 2011/05/06*/
  {0x30b4, 0x02},/*;modify for 900Mbps/lane 2011/05/06*/
  {0x3500, 0x00},/*ov init_setting from FAE 20110530*/
  {0x3501, 0xa6},/*ov init_setting from FAE 20110530*/
  {0x3502, 0x40},/*ov init_setting from FAE 20110530*/
  {0x3660, 0x80},
  {0x3708, 0xe4},
  {0x3800, 0x00},
  {0x3801, 0x04},
  {0x3802, 0x00},
  {0x3803, 0x04},
  {0x3804, 0x0c},
  {0x3805, 0xdb},
  {0x3806, 0x09},
  {0x3807, 0xab},
  {0x3808, 0x0c},
  {0x3809, 0xd0},
  {0x380a, 0x09},
  {0x380b, 0xa0},
  {0x380c, 0x0e},
  {0x380d, 0x18},
  {0x380e, 0x09},/*ov 8M_setting from FAE 20110530*/
  {0x380f, 0xc4},/*ov 8M_setting from FAE 20110530*/
  {0x3810, 0x00},
  {0x3811, 0x04},
  {0x3812, 0x00},
  {0x3813, 0x04},
  {0x3814, 0x11},
  {0x3815, 0x11},
  {0x3820, 0x10},/*ov 8M_setting from FAE 20110530  0x52*/
  {0x3821, 0x0e},/*ov 8M_setting from FAE 20110530  0x08*/
  {0x3a04, 0x09},
  {0x3a05, 0xa9},
  {0x4058, 0x00},
  {0x4512, 0x01},
  {0x4837, 0x09},/*ov 8M_setting from FAE 20110530*/
  {0x350b, 0x35},/*ov 8M_setting from FAE 20110530*/
};

/*TODO:should apply correct 16:9 size*/
static struct msm_camera_i2c_reg_conf ov8830_snap_wide_settings[] = {
#if 0 /*for 4 lanes -> 2 lanes */
/*
;----------------------------------------------
;Full size: 3264x2448, 912Mbps
; 3264x2448_22fps_2lane key setting key setting
; System Clock 198MHz
; MIPI Clock 921Mbpe
; FPS		:22
; HTS		:3608
; VTS		:2494
; Tline 	:18.2222us
; Max exp line	:2486
;---------------------------------------------
*/
	{0x3011,0x21},
	{0x3015,0xc8},
	{0x3090,0x02},
	{0x3091,0x21},
	{0x3092,0x01},
	{0x30b3,0x4d},
	{0x30b4,0x02},
	{0x3660,0x80},
	{0x3708,0xe4},
	{0x3800,0x00}, // x addr start H byte
	{0x3801,0x0c}, // x addr start L byte
	{0x3802,0x00}, // y addr start H byte
	{0x3803,0x0c}, // y addr start L byte
	{0x3804,0x0c}, // x addr end H byte
	{0x3805,0xd3}, // x addr end L byte
	{0x3806,0x09}, // y addr end H byte
	{0x3807,0xa3}, // y addr end L byte
	{0x3808,0x0c},
	{0x3809,0xc0},
	{0x380a,0x09},
	{0x380b,0x90},
	{0x380c,0x0e},
	{0x380d,0x18},
	{0x380e,0x09},
	{0x380f,0xbe},
	{0x3810,0x00},
	{0x3811,0x04},
	{0x3812,0x00},
	{0x3813,0x04},
	{0x3814,0x11},
	{0x3815,0x11},
	{0x3820,0x10},
	{0x3821,0x0e},
	{0x3a04,0x09},
	{0x3a05,0xa9},
	{0x4058,0x00},
	{0x4512,0x01},
	{0x4837,0x08},
	{0x350b,0x35},
#else  /*sync 8x60 vigor, rider*/

 #if 0
 {0x0100, 0x00},/*stream off by easter 20110530*/

  {0x0100, 0x00},/*for delay start*/
  {0x0100, 0x00},
  {0x0100, 0x00},
  {0x0100, 0x00},

  {0x0100, 0x00},
  {0x0100, 0x00},
  {0x0100, 0x00},
  {0x0100, 0x00},
  {0x0100, 0x00},
  {0x0100, 0x00},
  {0x0100, 0x00},
  {0x0100, 0x00},
  {0x0100, 0x00},
  {0x0100, 0x00},
  {0x0100, 0x00},
  {0x0100, 0x00},
  {0x0100, 0x00},
  {0x0100, 0x00},
  {0x0100, 0x00}, /*for delay end*/
#endif
  {0x3011, 0x21},
  {0x3015, 0xc8},
  {0x3090, 0x02},/*;modify for 21.1955fps 2011/05/06*/
  {0x3091, 0x10},/*;modify for 21.1955fps 2011/05/06*/
  {0x30b3, 0x4c},// 912 MHz //{0x30b3, 0x4b},/*;modify for 900Mbps/lane 2011/05/06*/
  {0x30b4, 0x02},/*;modify for 900Mbps/lane 2011/05/06*/
  {0x3500, 0x00},/*ov init_setting from FAE 20110530*/
  {0x3501, 0xa6},/*ov init_setting from FAE 20110530*/
  {0x3502, 0x40},/*ov init_setting from FAE 20110530*/
  {0x3660, 0x80},
  {0x3708, 0xe4},
  {0x3800, 0x00},
  {0x3801, 0x04},
  {0x3802, 0x00},
  {0x3803, 0x04},
  {0x3804, 0x0c},
  {0x3805, 0xdb},
  {0x3806, 0x09},
  {0x3807, 0xab},
  {0x3808, 0x0c},
  {0x3809, 0xd0},
  {0x380a, 0x09},
  {0x380b, 0xa0},
  {0x380c, 0x0e},
  {0x380d, 0x18},
  {0x380e, 0x09},/*ov 8M_setting from FAE 20110530*/
  {0x380f, 0xc4},/*ov 8M_setting from FAE 20110530*/
  {0x3810, 0x00},
  {0x3811, 0x04},
  {0x3812, 0x00},
  {0x3813, 0x04},
  {0x3814, 0x11},
  {0x3815, 0x11},
  {0x3820, 0x10},/*ov 8M_setting from FAE 20110530  0x52*/
  {0x3821, 0x0e},/*ov 8M_setting from FAE 20110530  0x08*/
  {0x3a04, 0x09},
  {0x3a05, 0xa9},
  {0x4058, 0x00},
  {0x4512, 0x01},
  {0x4837, 0x09},/*ov 8M_setting from FAE 20110530*/
  {0x350b, 0x35},/*ov 8M_setting from FAE 20110530*/
#if 0 /* move stream on to sensor_setting*/
  {0x0100, 0x01},/*stream on by easter 20110530*/
#endif

#endif
};

/* sync from ov8830_reg.c : ov8830_common_settings_array_mipi*/
static struct msm_camera_i2c_reg_conf ov8830_recommend_settings[] = {
#if 0 /* for 4 lans -> 2 lans */
/*
Full size: 3264x2448, 912Mbps
@@ Sensor initial setting 3264x2448_2lane_22fps
100 99 3264 2448
100 98 1 0
*/
	{0x0100,0x00},
	{0x0103,0x01},
	{0x0100,0x00},
	{0x0100,0x00},
	{0x0100,0x00},
	{0x0100,0x00},
	{0x0102,0x01},
	{0x3001,0x2a},
	{0x3002,0x88},
	{0x3005,0x00},
	{0x3011,0x21},
	{0x3015,0xc8},
	{0x301b,0xb4},
	{0x301d,0x02},
	{0x3021,0x00},
	{0x3022,0x00},
	{0x3081,0x02},
	{0x3083,0x01},
	{0x3090,0x02},
	{0x3091,0x21},
	{0x3092,0x01},
	{0x3093,0x00},
	{0x3094,0x00},
	{0x3098,0x03},
	{0x3099,0x1e},
	{0x309a,0x00},
	{0x309b,0x00},
	{0x30a2,0x01},
	{0x30b0,0x05},
	{0x30b2,0x00},
	{0x30b3,0x4d},
	{0x30b4,0x02},
	{0x30b5,0x04},
	{0x30b6,0x01},
	{0x3104,0xa1},
	{0x3106,0x01},
	{0x3400,0x04},
	{0x3401,0x00},
	{0x3402,0x04},
	{0x3403,0x00},
	{0x3404,0x04},
	{0x3405,0x00},
	{0x3406,0x01},
	{0x3500,0x03},
	{0x3501,0x9a},
	{0x3502,0x80},
	{0x3503,0x00},
	{0x3504,0x00},
	{0x3505,0x30},
	{0x3506,0x00},
	{0x3507,0x10},
	{0x3508,0x80},
	{0x3509,0x10},
	{0x350a,0x00},
	{0x350b,0x38},
	{0x3600,0x78},
	{0x3601,0x02},
	{0x3602,0x1c},
	{0x3604,0x38},
	{0x3620,0x64},
	{0x3621,0xb5},
	{0x3622,0x03},
	{0x3625,0x64},
	{0x3630,0x55},
	{0x3631,0xd2},
	{0x3632,0x00},
	{0x3633,0x34},
	{0x3634,0x03},
	{0x3660,0x80},
	{0x3662,0x10},
	{0x3665,0x00},
	{0x3666,0x00},
	{0x3667,0x00},
	{0x366a,0x80},
	{0x366c,0x00},
	{0x366d,0x00},
	{0x366e,0x00},
	{0x366f,0x20},
	{0x3680,0xb0},
	{0x3681,0x00},
	{0x3701,0x14},
	{0x3702,0x70},
	{0x3703,0x8c},
	{0x3704,0x52},
	{0x3705,0x02},
	{0x3708,0xe6},
	{0x3709,0x03},
	{0x370a,0x00},
	{0x370b,0x20},
	{0x370c,0x0c},
	{0x370d,0x11},
	{0x370e,0x00},
	{0x370f,0x00},
	{0x3710,0x00},
	{0x371c,0x01},
	{0x371f,0x0c},
	{0x3721,0x00},
	{0x3724,0x10},
	{0x3726,0x00},
	{0x372a,0x01},
	{0x3730,0x18},
	{0x3738,0x22},
	{0x3739,0x08},
	{0x373a,0x51},
	{0x373b,0x02},
	{0x373c,0x20},
	{0x373f,0x02},
	{0x3740,0x42},
	{0x3741,0x02},
	{0x3742,0x18},
	{0x3743,0x01},
	{0x3744,0x02},
	{0x3747,0x10},
	{0x374c,0x04},
	{0x3751,0xf0},
	{0x3752,0x00},
	{0x3753,0x00},
	{0x3754,0xc0},
	{0x3755,0x00},
	{0x3756,0x1a},
	{0x3758,0x00},
	{0x3759,0x0f},
	{0x375c,0x04},
	{0x3767,0x01},
	{0x376b,0x44},
	{0x3774,0x10},
	{0x3776,0x00},
	{0x377f,0x08},
	{0x3780,0x22},
	{0x3781,0xcc},
	{0x3784,0x2c},
	{0x3785,0x1e},
	{0x3786,0x08},
	{0x378f,0xf5},
	{0x3791,0xb0},
	{0x3795,0x00},
	{0x3796,0x64},
	{0x3797,0x11},
	{0x3798,0x30},
	{0x3799,0x41},
	{0x379a,0x07},
	{0x379b,0xb0},
	{0x379c,0x0c},
	{0x37c5,0x00},
	{0x37c6,0xa0},
	{0x37c7,0x00},
	{0x37c9,0x00},
	{0x37ca,0x00},
	{0x37cb,0x00},
	{0x37cc,0x00},
	{0x37cd,0x00},
	{0x37ce,0x01},
	{0x37cf,0x00},
	{0x37d1,0x01},
	{0x37de,0x00},
	{0x37df,0x00},
	{0x3800,0x00},
	{0x3801,0x0c},
	{0x3802,0x00},
	{0x3803,0x0c},
	{0x3804,0x0c},
	{0x3805,0xd3},
	{0x3806,0x09},
	{0x3807,0xa3},
	{0x3808,0x0c},
	{0x3809,0xc0},
	{0x380a,0x09},
	{0x380b,0x90},
	{0x380c,0x0e},
	{0x380d,0x18},
	{0x380e,0x09},
	{0x380f,0xbe},
	{0x3810,0x00},
	{0x3811,0x04},
	{0x3812,0x00},
	{0x3813,0x04},
	{0x3814,0x11},
	{0x3815,0x11},
	{0x3820,0x10},
	{0x3821,0x0e},
	{0x3823,0x00},
	{0x3824,0x00},
	{0x3825,0x00},
	{0x3826,0x00},
	{0x3827,0x00},
	{0x382a,0x04},
	{0x3a04,0x09},
	{0x3a05,0xa9},
	{0x3a06,0x00},
	{0x3a07,0xf8},
	{0x3b00,0x00},
	{0x3b02,0x00},
	{0x3b03,0x00},
	{0x3b04,0x00},
	{0x3b05,0x00},
	{0x3d00,0x00},
	{0x3d01,0x00},
	{0x3d02,0x00},
	{0x3d03,0x00},
	{0x3d04,0x00},
	{0x3d05,0x00},
	{0x3d06,0x00},
	{0x3d07,0x00},
	{0x3d08,0x00},
	{0x3d09,0x00},
	{0x3d0a,0x00},
	{0x3d0b,0x00},
	{0x3d0c,0x00},
	{0x3d0d,0x00},
	{0x3d0e,0x00},
	{0x3d0f,0x00},
	{0x3d80,0x00},
	{0x3d81,0x00},
	{0x3d84,0x00},
	{0x4000,0x10},
	{0x4001,0x06},
	{0x4002,0x45},
	{0x4004,0x04},
	{0x4005,0x18},
	{0x4006,0x16},
	{0x4008,0x24},
	{0x4009,0x10},
	{0x4100,0x1d},
	{0x4101,0x02},
	{0x4102,0x24},
	{0x4103,0x03},
	{0x4104,0x5b},
	{0x4307,0x30},
	{0x4315,0x00},
	{0x4511,0x05},
	{0x4512,0x01},
	{0x4805,0x01},
	{0x4806,0x00},
	{0x481f,0x36},
	{0x4826,0x32},
	{0x4831,0x64},
	{0x4837,0x09},
	{0x4a00,0xaa},
	{0x4a03,0x01},
	{0x4a05,0x08},
	{0x4a0a,0x88},
	{0x5000,0x06},
	{0x5001,0x01},
	{0x5002,0x80},
	{0x5003,0x20},
	{0x5013,0x00},
	{0x5046,0x4a},
	{0x5780,0x1c},
	{0x5786,0x20},
	{0x5787,0x10},
	{0x5788,0x18},
	{0x578a,0x04},
	{0x578b,0x02},
	{0x578c,0x02},
	{0x578e,0x06},
	{0x578f,0x02},
	{0x5790,0x02},
	{0x5791,0xff},
	{0x5a08,0x02},
	{0x5e00,0x00},
	{0x5e10,0x0c},
	{0x0100,0x01},
#else /*sync rider , vigor*/
{0x0100, 0x00},
 {0x0103, 0x01},
 {0x0100, 0x00},
 {0x0100, 0x00},
 {0x0100, 0x00},
 {0x0100, 0x00},
 {0x0102, 0x01},  /*ov init_setting from FAE 20110530*/

#if 0
   {0x0100, 0x00},	/*for delay start easter 20110530*/
   {0x0100, 0x00},
   {0x0100, 0x00},
   {0x0100, 0x00},
   {0x0100, 0x00},
   {0x0100, 0x00},
   {0x0100, 0x00},
   {0x0100, 0x00},
   {0x0100, 0x00},
   {0x0100, 0x00},
   {0x0100, 0x00},
   {0x0100, 0x00},
   {0x0100, 0x00},
   {0x0100, 0x00},
   {0x0100, 0x00}, /*for delay end 20110530*/
#endif
 {0x3000, 0x00},
 {0x3001, 0x2a},
 {0x3002, 0x88},
 {0x3003, 0x00},
 {0x3004, 0x00},
 {0x3005, 0x00},
 {0x3006, 0x00},
 {0x3007, 0x00},
 {0x3008, 0x00},
 {0x3009, 0x00},
 {0x3011, 0x21},
 {0x3012, 0x08},
 {0x3013, 0x10},
 {0x3014, 0x00},
 {0x3015, 0xc8},
 {0x3016, 0xf0},
 {0x3017, 0xf0},
 {0x3018, 0xf0},
 {0x301b, 0xb4},
 {0x301d, 0x02}, /*ov init_setting from FAE 20110530*/
 {0x3021, 0x00},
 {0x3022, 0x00},
 {0x3024, 0x00},
 {0x3026, 0x00},
 {0x3027, 0x00},
 {0x3081, 0x02},
 {0x3083, 0x01},
 {0x3090, 0x02},
 {0x3091, 0x12},
 {0x3092, 0x00},
 {0x3093, 0x00},
 {0x3098, 0x03},
 {0x3099, 0x1e},
 {0x309a, 0x00},
 {0x309b, 0x00},
 {0x30a2, 0x01},
 {0x30b0, 0x05},
 {0x30b2, 0x00},
 {0x30b3, 0x54},
 {0x30b4, 0x02},
 {0x30b5, 0x04},
 {0x30b6, 0x01},
 {0x3104, 0xa1},
 {0x3106, 0x01},
 {0x3300, 0x00},
 {0x3400, 0x04},
 {0x3401, 0x00},
 {0x3402, 0x04}, /*ov init_setting from FAE 20110530*/
 {0x3403, 0x00},
 {0x3404, 0x04}, /*ov init_setting from FAE 20110530*/
 {0x3405, 0x00},
 {0x3406, 0x01},
 {0x3500, 0x00},/*{0x3500, 0x00}, //ov init_setting from FAE 20110530*/
 {0x3501, 0x4b},/*{0x3501, 0x4c}, //ov init_setting from FAE 20110530*/
 {0x3502, 0x40},/*{0x3502, 0x80}, //ov init_setting from FAE 20110530*/
 {0x3503, 0x07},
 {0x3504, 0x00},
 {0x3505, 0x30},
 {0x3506, 0x00},
 {0x3507, 0x08},
 {0x3508, 0x80},
 {0x3509, 0x10},
 {0x350a, 0x00},
 {0x350b, 0xbf},/*{0x350b, 0x38},//ov init_setting from FAE 20110530*/
 {0x350c, 0x00},
 {0x350d, 0x00},
 {0x3600, 0x78},
 {0x3601, 0x02},
 {0x3602, 0x1c},
 {0x3604, 0x38},
 {0x3620, 0x64},
 {0x3625, 0x64}, /*ov init_setting from FAE 20110530*/
 {0x3621, 0xb5},
 {0x3622, 0x03},
 {0x3630, 0x55},
 {0x3631, 0xd2},
 {0x3632, 0x00},
 {0x3633, 0x34},
 {0x3634, 0x03},
 {0x3660, 0x80},
 {0x3662, 0x10},
 {0x3665, 0x00},
 {0x3666, 0x00},
 {0x3667, 0x00},
 {0x366a, 0x80},
 {0x366c, 0x00},
 {0x366d, 0x00},
 {0x366e, 0x00},
 {0x366f, 0x20}, /*ov init_setting from FAE 20110530*/
 {0x3680, 0xe0},
 {0x3681, 0x00},
 {0x3701, 0x14},
 {0x3702, 0xbf},
 {0x3703, 0x8c},
 {0x3704, 0x78},
 {0x3705, 0x02},
 {0x3708, 0xe4},
 {0x3709, 0x03},
 {0x370a, 0x00},
 {0x370b, 0x20},
 {0x370c, 0x0c},
 {0x370d, 0x11},
 {0x370e, 0x00},
 {0x370f, 0x00},
 {0x3710, 0x00},
 {0x371c, 0x01},
 {0x371f, 0x0c},
 {0x3721, 0x00},
 {0x3724, 0x10},
 {0x3726, 0x00},
 {0x372a, 0x01},
 {0x3730, 0x18},
 {0x3738, 0x22},
 {0x3739, 0x08},
 {0x373a, 0x51},
 {0x373b, 0x02},
 {0x373c, 0x20},
 {0x373f, 0x02},
 {0x3740, 0x42},
 {0x3741, 0x02},
 {0x3742, 0x18},
 {0x3743, 0x01},
 {0x3744, 0x02},
 {0x3747, 0x10},
 {0x374c, 0x04},
 {0x3751, 0xf0},
 {0x3752, 0x00},
 {0x3753, 0x00},
 {0x3754, 0xc0},
 {0x3755, 0x00},
 {0x3756, 0x1a},
 {0x3758, 0x00},
 {0x3759, 0x0f},
 {0x375c, 0x04},
 {0x3767, 0x01},
 {0x376b, 0x44},
   {0x3774, 0x10}, /*ov init_setting from FAE 20110530*/
 {0x3776, 0x00},
 {0x377f, 0x08},
 {0x3780, 0x22},
 {0x3781, 0x0c},
 {0x3784, 0x2c},
 {0x3785, 0x1e},
 {0x378f, 0xf5},
 {0x3791, 0xb0},
 {0x3795, 0x00},
 {0x3796, 0x64},
 {0x3797, 0x11},
 {0x3798, 0x30},
 {0x3799, 0x41},
   {0x379a, 0x07}, /*ov init_setting from FAE 20110530*/
   {0x379b, 0xb0}, /*ov init_setting from FAE 20110530*/
 {0x379c, 0x0c},
 {0x37c0, 0x00},
 {0x37c1, 0x00},
 {0x37c2, 0x00},
 {0x37c3, 0x00},
 {0x37c4, 0x00},
 {0x37c5, 0x00},
 {0x37c6, 0xa0},
 {0x37c7, 0x00},
 {0x37c8, 0x00},
 {0x37c9, 0x00},
 {0x37ca, 0x00},
 {0x37cb, 0x00},
 {0x37cc, 0x00},
 {0x37cd, 0x00},
 {0x37ce, 0x01},
 {0x37cf, 0x00},
   {0x37d1, 0x01}, /*ov init_setting from FAE 20110530*/
 {0x37de, 0x00},
 {0x37df, 0x00},
 {0x3800, 0x00},
 {0x3801, 0x28},
 {0x3802, 0x00},
 {0x3803, 0x20},
 {0x3804, 0x0c},
 {0x3805, 0xb7},
 {0x3806, 0x09},
 {0x3807, 0x8f},
 {0x3808, 0x06},
 {0x3809, 0x40},
 {0x380a, 0x04},
 {0x380b, 0xb0},
 {0x380c, 0x0e},
 {0x380d, 0x18},
 {0x380e, 0x14},/*{0x380e, 0x07}, //ov init_setting from FAE 20110530*/
 {0x380f, 0xc9},/*{0x380f, 0xd0}, //ov init_setting from FAE 20110530*/
 {0x3810, 0x00},
 {0x3811, 0x04},
 {0x3812, 0x00},
 {0x3813, 0x04},
 {0x3814, 0x31},
 {0x3815, 0x31},
   {0x3820, 0x11},
   {0x3821, 0x0f},
   {0x3823, 0x00}, /*ov init_setting from FAE 20110530*/
   {0x3824, 0x00}, /*ov init_setting from FAE 20110530*/
   {0x3825, 0x00}, /*ov init_setting from FAE 20110530*/
   {0x3826, 0x00}, /*ov init_setting from FAE 20110530*/
   {0x3827, 0x00}, /*ov init_setting from FAE 20110530*/
 {0x382a, 0x04},
 {0x3a04, 0x04},
 {0x3a05, 0xc9},
 {0x3a06, 0x00},
 {0x3a07, 0xf8},
 {0x3a18, 0x00},
 {0x3a19, 0x00},
 {0x3b00, 0x00},
 {0x3b01, 0x00},
 {0x3b02, 0x00},
 {0x3b03, 0x00},
 {0x3b04, 0x00},
 {0x3b05, 0x00},
 {0x3d00, 0x00},
 {0x3d01, 0x00},
 {0x3d02, 0x00},
 {0x3d03, 0x00},
 {0x3d04, 0x00},
 {0x3d05, 0x00},
 {0x3d06, 0x00},
 {0x3d07, 0x00},
 {0x3d08, 0x00},
 {0x3d09, 0x00},
 {0x3d0a, 0x00},
 {0x3d0b, 0x00},
 {0x3d0c, 0x00},
 {0x3d0d, 0x00},
 {0x3d0e, 0x00},
 {0x3d0f, 0x00},
 {0x3d80, 0x00},
 {0x3d81, 0x00},
 {0x3d84, 0x00},
 {0x3e07, 0x20},
 {0x4000, 0x10},
 {0x4001, 0x04},
 {0x4002, 0x45},
 {0x4004, 0x02},
 {0x4005, 0x18},
   {0x4006, 0x16}, /*ov init_setting from FAE 20110530*/
   {0x4008, 0x20}, /*ov init_setting from FAE 20110530*/
 {0x4009, 0x10},
 {0x400c, 0x00},
 {0x400d, 0x00},
 {0x4058, 0x01},
   {0x4101, 0x12}, /*ov init_setting from FAE 20110530*/
 {0x4104, 0x5b},
 {0x4303, 0x00},
 {0x4304, 0x08},
 {0x4307, 0x30},
 {0x4315, 0x00},
 {0x4511, 0x05},
 {0x4512, 0x00},
 {0x4750, 0x00},
 {0x4751, 0x00},
 {0x4752, 0x00},
 {0x4753, 0x00},
 //{0x4800, 0x44}, // change as continue mode 20120313
 {0x4805, 0x01},
 {0x4806, 0x00},
 {0x4816, 0x00}, //for test
 {0x481f, 0x36},
 {0x4831, 0x6c},
 {0x4837, 0x0d},
 {0x4a00, 0xaa},
 {0x4a03, 0x01},
 {0x4a05, 0x08},
 {0x4a0a, 0x88},
 {0x5000, 0x06},
 {0x5001, 0x01},
 {0x5002, 0x80},
 {0x5003, 0x20},
 {0x5013, 0x00},
 {0x5046, 0x4a},
   {0x5780, 0x1c}, /*ov init_setting from FAE 20110530*/
 {0x5786, 0x20},
 {0x5787, 0x10},
 {0x5788, 0x18},
   {0x578a, 0x04}, /*ov init_setting from FAE 20110530*/
   {0x578b, 0x02}, /*ov init_setting from FAE 20110530*/
   {0x578c, 0x02}, /*ov init_setting from FAE 20110530*/
   {0x578e, 0x06}, /*ov init_setting from FAE 20110530*/
   {0x578f, 0x02}, /*ov init_setting from FAE 20110530*/
 {0x5790, 0x02},
 {0x5791, 0xff},
   {0x5a08, 0x02}, /*ov init_setting from FAE 20110530*/
 {0x5e00, 0x00},
 {0x5e10, 0x0c},
 {0x0100, 0x01}, /*remmove stream off by easter 20110530*/

#endif
};

static struct v4l2_subdev_info ov8830_subdev_info[] = {
	{
	.code   = V4L2_MBUS_FMT_SBGGR10_1X10,
	.colorspace = V4L2_COLORSPACE_JPEG,
	.fmt    = 1,
	.order    = 0,
	},
	/* more can be supported, to be added later */
};

static struct msm_camera_i2c_conf_array ov8830_init_conf[] = {
	/*{&ov8830_mipi_settings[0],ARRAY_SIZE(ov8830_mipi_settings), 0, MSM_CAMERA_I2C_BYTE_DATA},*/
	{&ov8830_recommend_settings[0],
	ARRAY_SIZE(ov8830_recommend_settings), 0, MSM_CAMERA_I2C_BYTE_DATA},
	/*{&ov8830_pll_settings[0],ARRAY_SIZE(ov8830_pll_settings), 0, MSM_CAMERA_I2C_BYTE_DATA},*/
};

static struct msm_camera_i2c_conf_array ov8830_confs[] = {
	{&ov8830_snap_settings[0],
	ARRAY_SIZE(ov8830_snap_settings), 0, MSM_CAMERA_I2C_BYTE_DATA},
	{&ov8830_prev_settings[0],
	ARRAY_SIZE(ov8830_prev_settings), 0, MSM_CAMERA_I2C_BYTE_DATA},
	{&ov8830_video_settings[0],
	ARRAY_SIZE(ov8830_video_settings), 0, MSM_CAMERA_I2C_BYTE_DATA},
	{&ov8830_fast_video_settings[0],
	ARRAY_SIZE(ov8830_fast_video_settings), 0, MSM_CAMERA_I2C_BYTE_DATA},
	{&ov8830_night_settings[0],
	ARRAY_SIZE(ov8830_night_settings), 0, MSM_CAMERA_I2C_BYTE_DATA},
	{&ov8830_snap_wide_settings[0],
	ARRAY_SIZE(ov8830_snap_wide_settings), 0, MSM_CAMERA_I2C_BYTE_DATA},

};

static struct msm_sensor_output_info_t ov8830_dimensions[] = {
	{/*full size*/
		.x_output = 0xCD0, /* 3280 */
		.y_output = 0x9A0, /* 2464 */
		.line_length_pclk = 0xE18, /* 3608 */
		.frame_length_lines = 0x9C4, /* 2500 */
		.vt_pixel_clk = 182400000,
		.op_pixel_clk = 182400000,
		.binning_factor = 1,
		.x_addr_start = 0x0,
		.y_addr_start = 0x0,
		.x_addr_end = 0xCCF,
		.y_addr_end = 0x99F,
		.x_even_inc = 1,
		.x_odd_inc = 1,
		.y_even_inc = 1,
		.y_odd_inc = 1,
		.binning_rawchip = 0x11,
	},
	{/*Q size*/
		.x_output = 0x668, /* 1640 */
		.y_output = 0x4D0, /* 1224 */
		.line_length_pclk = 0xE18, /* 3608 */
#ifdef CONFIG_RAWCHIP
		.frame_length_lines = 0x4F4,
#else
		.frame_length_lines = 0x4E0, //????
#endif
		.vt_pixel_clk = 129600000,
		.op_pixel_clk = 129600000,
		.binning_factor = 1,
		.x_addr_start = 0,
		.y_addr_start = 0,
		.x_addr_end = 0xCDF,
		.y_addr_end = 0x9AF,
		.x_even_inc = 1,
		.x_odd_inc = 3,
		.y_even_inc = 1,
		.y_odd_inc = 3,
		.binning_rawchip = 0x22,
	},
	{/*video size*/
		.x_output = 0xC10, /* 3088 */
		.y_output = 0x6C8, /* 1736 */
		.line_length_pclk = 0xE18,
#ifdef CONFIG_RAWCHIP
		.frame_length_lines = 0x75D,
#else
		.frame_length_lines = 0x75D,
#endif
		.vt_pixel_clk = 182400000,
		.op_pixel_clk = 182400000,
		.binning_factor = 1,
		.x_addr_start = 0x062,
		.y_addr_start = 0x16C,
		.x_addr_end = 0xC6D,
		.y_addr_end = 0x833,
		.x_even_inc = 1,
		.x_odd_inc = 1,
		.y_even_inc = 1,
		.y_odd_inc = 1,
		.binning_rawchip = 0x11,
	},
	{/*fast video size*/
/*100 fps*/
		.x_output = 0x668, /* 1640 */
		.y_output = 0x394, /* 916 */
		.line_length_pclk = 0xE18, /* 3608 */
#ifdef CONFIG_RAWCHIP
		.frame_length_lines = 0x222,
#else
		.frame_length_lines = 0x22A, /* 554 */
#endif
		.vt_pixel_clk = 182400000,
		.op_pixel_clk = 182400000,
		.binning_factor = 1,
		.x_addr_start = 0,
		.y_addr_start = 0x118,
		.x_addr_end = 0xCDF,
		.y_addr_end = 0x877,
		.x_even_inc = 1,
		.x_odd_inc = 3,
		.y_even_inc = 1,
		.y_odd_inc = 7,
		.binning_rawchip = 0x22,
	},

	{/*night mode*/
		.x_output = 0xCD0, /* 3280 */
		.y_output = 0x9A0, /* 2464 */
		.line_length_pclk = 0xE18, /* 3608 */
		.frame_length_lines = 0x9C8, /* 2500 */
		.vt_pixel_clk = 182400000,
		.op_pixel_clk = 182400000,
		.binning_factor = 1,
		.x_addr_start = 0x0,
		.y_addr_start = 0x0,
		.x_addr_end = 0xCCF,
		.y_addr_end = 0x99F,
		.x_even_inc = 1,
		.x_odd_inc = 1,
		.y_even_inc = 1,
		.y_odd_inc = 1,
		.binning_rawchip = 0x11,
	},
	{/*wide size*//*TODO:should apply correct 16:9 size*/
		.x_output = 0xCD0, /* 3280 */
		.y_output = 0x9A0, /* 2464 */
		.line_length_pclk = 0xE18, /* 3608 */
		.frame_length_lines = 0x9C4, /* 2500 */
		.vt_pixel_clk = 182400000,
		.op_pixel_clk = 182400000,
		.binning_factor = 1,
		.x_addr_start = 0x0,
		.y_addr_start = 0x0,
		.x_addr_end = 0xCCF,
		.y_addr_end = 0x99F,
		.x_even_inc = 1,
		.x_odd_inc = 1,
		.y_even_inc = 1,
		.y_odd_inc = 1,
		.binning_rawchip = 0x11,
	},
};

static struct msm_camera_csid_vc_cfg ov8830_cid_cfg[] = {
	{0, CSI_RAW10, CSI_DECODE_10BIT},
	{1, CSI_EMBED_DATA, CSI_DECODE_8BIT},
};

static struct msm_camera_csi2_params ov8830_csi_params = {
	.csid_params = {
		.lane_assign = 0xe4,
		.lane_cnt = 2,
		.lut_params = {
			.num_cid = 2,
			.vc_cfg = ov8830_cid_cfg,
		},
	},
	.csiphy_params = {
		.lane_cnt = 2,
		.settle_cnt = 0x1B,
	},
};

static struct msm_camera_csi2_params *ov8830_csi_params_array[] = {
	&ov8830_csi_params,
	&ov8830_csi_params,
	&ov8830_csi_params,
	&ov8830_csi_params,
	&ov8830_csi_params,
	&ov8830_csi_params
};

static struct msm_sensor_output_reg_addr_t ov8830_reg_addr = {
	.x_output = 0x3808,
	.y_output = 0x380a,
	.line_length_pclk = 0x380c,
	.frame_length_lines = 0x380e,
};

static struct msm_sensor_id_info_t ov8830_id_info = {
	.sensor_id_reg_addr = 0x300A,
	.sensor_id = 0x8830,
};

static struct msm_sensor_exp_gain_info_t ov8830_exp_gain_info = {
	.coarse_int_time_addr = 0x3501,
	.global_gain_addr = 0x3508,
	.vert_offset = 16,
	.min_vert = 4, /* min coarse integration time */ /* HTC Angie 20111019 - Fix FPS */
	.sensor_max_linecount = 65519, /* sensor max linecount = max unsigned value of linecount register size - vert_offset */ /* HTC ben 20120229 */
};

#if 0 /*This is s5k4h2yx code mark it*/
static uint32_t vcm_clib;
static uint16_t vcm_clib_min,vcm_clib_med,vcm_clib_max;

static void ov8830_read_vcm_clib(struct msm_sensor_ctrl_t *s_ctrl)
{
	uint8_t rc=0;
	unsigned short info_value = 0;

	struct msm_camera_i2c_client *ov8830_msm_camera_i2c_client = s_ctrl->sensor_i2c_client;

	vcm_clib =0;
	vcm_clib_min = 0;
	vcm_clib_med = 0;
	vcm_clib_max = 0;


	pr_info("%s: sensor OTP information:\n", __func__);

	/* testmode disable */
	rc = msm_camera_i2c_write_b(ov8830_msm_camera_i2c_client, 0x3A1C, 0x00);
	if (rc < 0)
		pr_err("%s: i2c_write_b 0x3A1C fail\n", __func__);

	/* Initialize */
	rc = msm_camera_i2c_write_b(ov8830_msm_camera_i2c_client, 0x0A00, 0x04);
	if (rc < 0)
		pr_err("%s: i2c_write_b 0x0A00 (Start) fail\n", __func__);

	mdelay(4);

	vcm_clib =0;
	rc = msm_camera_i2c_write_b(ov8830_msm_camera_i2c_client, 0x0A02, 5);
	if (rc < 0)
		pr_err("%s: i2c_write_b 0x0A02 (select page %d) fail\n", __func__, 5);
			/* Set Read Mode */
	rc = msm_camera_i2c_write_b(ov8830_msm_camera_i2c_client, 0x0A00, 0x01);
	if (rc < 0)
		pr_err("%s: i2c_write_b 0x0A00: Set read mode fail\n", __func__);

 	rc = msm_camera_i2c_read_b(ov8830_msm_camera_i2c_client, (0x0A04), &info_value);
	if (rc < 0)
		pr_err("%s: i2c_read_b 0x%x fail\n", __func__, (0x0A04));
	else
		{
		pr_info("%s: i2c_read_b 0x%x\n", __func__, info_value);
		vcm_clib = (vcm_clib << 8) | info_value;
		}
 	rc = msm_camera_i2c_read_b(ov8830_msm_camera_i2c_client, (0x0A05), &info_value);
	if (rc < 0)
		pr_err("%s: i2c_read_b 0x%x fail\n", __func__, (0x0A05));
	else
		{
		pr_info("%s: i2c_read_b 0x%x\n", __func__, info_value);
		vcm_clib = (vcm_clib << 8) | info_value;
		}

	//parsing into min/med/max
	if(vcm_clib >> 8 == 0x03)//SHARP
		{
		  uint32_t p;

		  rc = msm_camera_i2c_read_b(ov8830_msm_camera_i2c_client, (0x0A0C), &info_value);
		  if (rc < 0)
			  pr_err("%s: i2c_read_b 0x%x fail\n", __func__, (0x0A0C));
		  else
			  {
			  pr_info("%s: i2c_read_b 0x%x\n", __func__, info_value);
			  vcm_clib = (vcm_clib << 8) | info_value;
			  }
		  rc = msm_camera_i2c_read_b(ov8830_msm_camera_i2c_client, (0x0A0D), &info_value);
		  if (rc < 0)
			  pr_err("%s: i2c_read_b 0x%x fail\n", __func__, (0x0A0D));
		  else
			  {
			  pr_info("%s: i2c_read_b 0x%x\n", __func__, info_value);
			  vcm_clib = (vcm_clib << 8) | info_value;
			  }

		  p=((vcm_clib & 0x0000FFFF) ) >> 3 ;
		  vcm_clib_min= p - 20;
		  vcm_clib_max= p + 26;
		  vcm_clib_med= (vcm_clib_max + vcm_clib_min)/2 -26/4;
		  pr_info("%s: VCM clib=0x%x, [Sharp] (p=%d) min/med/max=%d %d %d\n"
			  , __func__, vcm_clib, p, vcm_clib_min, vcm_clib_med, vcm_clib_max);
		}
	else
		{
    		vcm_clib =0;
    		rc = msm_camera_i2c_write_b(ov8830_msm_camera_i2c_client, 0x0A02, 16);
    		if (rc < 0)
    			pr_err("%s: i2c_write_b 0x0A02 (select page %d) fail\n", __func__, 16);
    				/* Set Read Mode */
    		rc = msm_camera_i2c_write_b(ov8830_msm_camera_i2c_client, 0x0A00, 0x01);
    		if (rc < 0)
    			pr_err("%s: i2c_write_b 0x0A00: Set read mode fail\n", __func__);
    		
    		rc = msm_camera_i2c_read_b(ov8830_msm_camera_i2c_client, (0x0A04), &info_value);
    		if (rc < 0)
    			pr_err("%s: i2c_read_b 0x%x fail\n", __func__, (0x0A04));
    		else
    			{
    			pr_info("%s: i2c_read_b 0x%x\n", __func__, info_value);
    			vcm_clib = (vcm_clib << 8) | info_value;
    			}
    		rc = msm_camera_i2c_read_b(ov8830_msm_camera_i2c_client, (0x0A05), &info_value);
    		if (rc < 0)
    			pr_err("%s: i2c_read_b 0x%x fail\n", __func__, (0x0A05));
    		else
    			{
    			pr_info("%s: i2c_read_b 0x%x\n", __func__, info_value);
    			vcm_clib = (vcm_clib << 8) | info_value;
    			}
    
    		if(vcm_clib >> 8 == 0x04)//Lite-On
    		{
    		  uint32_t p;
    
    		  rc = msm_camera_i2c_read_b(ov8830_msm_camera_i2c_client, (0x0A0E), &info_value);
    		  if (rc < 0)
    			  pr_err("%s: i2c_read_b 0x%x fail\n", __func__, (0x0A0E));
    		  else
    			  {
    			  pr_info("%s: i2c_read_b 0x%x\n", __func__, info_value);
    			  vcm_clib = (vcm_clib << 16) | info_value;
    			  }
    
    		  p=((vcm_clib & 0x000000FF) + 0x00000080) >> 3 ;
    		  vcm_clib_min= p - 20;
    		  vcm_clib_max= p + 26;
    		  vcm_clib_med= (vcm_clib_max + vcm_clib_min)/2 -26/4;
			  pr_info("%s: VCM clib=0x%x, [Lite-On] (p=%d) min/med/max=%d %d %d\n"
				  , __func__, vcm_clib, p, vcm_clib_min, vcm_clib_med, vcm_clib_max);
    		}
		}
	if(((vcm_clib & 0x0000FFFF) == 0x0000) || (vcm_clib_min==0 && vcm_clib_med==0 && vcm_clib_max==0)
		||(//protect vcm range within theoratical
		     (DEFAULT_VCM_MAX < vcm_clib_max) || (DEFAULT_VCM_MAX < vcm_clib_med) || (DEFAULT_VCM_MAX < vcm_clib_min)
		  || (DEFAULT_VCM_MIN > vcm_clib_max) || (DEFAULT_VCM_MIN > vcm_clib_med) || (DEFAULT_VCM_MIN > vcm_clib_min)
		  || ((vcm_clib_med < vcm_clib_min) || (vcm_clib_med > vcm_clib_max))
		))
		{
		  vcm_clib_min=DEFAULT_VCM_MIN;
		  vcm_clib_med=DEFAULT_VCM_MED;
		  vcm_clib_max=DEFAULT_VCM_MAX;
		}


	pr_info("%s: VCM clib=0x%x, min/med/max=%d %d %d\n"
		, __func__, vcm_clib, vcm_clib_min, vcm_clib_med, vcm_clib_max);

	return;

}

static int lens_info;	//	IR: 5;	BG: 6;

static void ov8830_read_lens_info(struct msm_sensor_ctrl_t *s_ctrl)
{
	int32_t  rc;
	int page = 0;
	unsigned short info_value = 0, info_index = 0;
	unsigned short  OTP[10] = {0};
	struct msm_camera_i2c_client *s5k4e5yx_msm_camera_i2c_client = s_ctrl->sensor_i2c_client;

	lens_info = 6;	//default: BG

	pr_info("[CAM]%s\n", __func__);
	pr_info("%s: sensor OTP information:\n", __func__);

	/* testmode disable */
	rc = msm_camera_i2c_write_b(s5k4e5yx_msm_camera_i2c_client, 0x3A1C, 0x00);
	if (rc < 0)
		pr_err("%s: i2c_write_b 0x3A1C fail\n", __func__);

	/* Initialize */
	rc = msm_camera_i2c_write_b(s5k4e5yx_msm_camera_i2c_client, 0x0A00, 0x04);
	if (rc < 0)
		pr_err("%s: i2c_write_b 0x0A00 (Start) fail\n", __func__);

	mdelay(4);

	/*Read Page 20 to Page 16*/
	info_index = 1;
	info_value = 0;
	memset(OTP, 0, sizeof(OTP));

	for (page = 20; page >= 16; page--) {
		rc = msm_camera_i2c_write_b(s5k4e5yx_msm_camera_i2c_client, 0x0A02, page);
		if (rc < 0)
			pr_err("%s: i2c_write_b 0x0A02 (select page %d) fail\n", __func__, page);

		/* Set Read Mode */
		rc = msm_camera_i2c_write_b(s5k4e5yx_msm_camera_i2c_client, 0x0A00, 0x01);
		if (rc < 0)
			pr_err("%s: i2c_write_b 0x0A00: Set read mode fail\n", __func__);

		/* 0x0A04~0x0A0D: read Information 0~9 according to SPEC*/
		rc = msm_camera_i2c_read_b(s5k4e5yx_msm_camera_i2c_client, (0x0A04 + info_index), &info_value);
		if (rc < 0)
			pr_err("%s: i2c_read_b 0x%x fail\n", __func__, (0x0A04 + info_index));

		 /* some values of fuseid are maybe zero */
		if (((info_value&0x0F) != 0) || page == 0)
			break;
	}
	OTP[info_index] = (short)(info_value&0x0F);

	if (OTP[1] != 0) {
		pr_info("Get Fuseid from Page20 to Page16\n");
		goto get_done;
	}

	/*Read Page 4 to Page 0*/
	info_index = 1;
	info_value = 0;
	memset(OTP, 0, sizeof(OTP));

	for (page = 4; page >= 0; page--) {
		rc = msm_camera_i2c_write_b(s5k4e5yx_msm_camera_i2c_client, 0x0A02, page);
		if (rc < 0)
			pr_err("%s: i2c_write_b 0x0A02 (select page %d) fail\n", __func__, page);

		/* Set Read Mode */
		rc = msm_camera_i2c_write_b(s5k4e5yx_msm_camera_i2c_client, 0x0A00, 0x01);
		if (rc < 0)
			pr_err("%s: i2c_write_b 0x0A00: Set read mode fail\n", __func__);

		/* 0x0A04~0x0A0D: read Information 0~9 according to SPEC*/
		rc = msm_camera_i2c_read_b(s5k4e5yx_msm_camera_i2c_client, (0x0A04 + info_index), &info_value);
		if (rc < 0)
			pr_err("%s: i2c_read_b 0x%x fail\n", __func__, (0x0A04 + info_index));

		 /* some values of fuseid are maybe zero */
		if (((info_value & 0x0F) != 0) || page == 0)
			break;
	}
	OTP[info_index] = (short)(info_value&0x0F);

get_done:
	/* interface disable */
	rc = msm_camera_i2c_write_b(s5k4e5yx_msm_camera_i2c_client, 0x0A00, 0x00);
	if (rc < 0)
		pr_err("%s: i2c_write_b 0x0A00 (Stop) fail\n", __func__);

	pr_info("%s: LensID=%x\n", __func__, OTP[1]);

	if (OTP[1] == 5)	// IR
		lens_info = OTP[1];

	return;
}
#endif
static int ov8830_sensor_config(void __user *argp)
{
	return msm_sensor_config(&ov8830_s_ctrl, argp);
}

static int ov8830_sensor_open_init(const struct msm_camera_sensor_info *data)
{
	int rc;

	if (data->sensor_platform_info)
		ov8830_s_ctrl.mirror_flip = data->sensor_platform_info->mirror_flip;

	rc = msm_sensor_open_init(&ov8830_s_ctrl, data);
	if (rc < 0) {
		pr_err("%s failed to sensor open init\n", __func__);
		return rc;
	}

#if 0
	/* Apply sensor mirror/flip */
	if (ov8830_s_ctrl.mirror_flip == CAMERA_SENSOR_MIRROR_FLIP)
		value = OV8830_READ_MIRROR_FLIP;
	else if (ov8830_s_ctrl.mirror_flip == CAMERA_SENSOR_MIRROR)
		value = OV8830_READ_MIRROR;
	else if (ov8830_s_ctrl.mirror_flip == CAMERA_SENSOR_FLIP)
		value = OV8830_READ_FLIP;
	else
		value = OV8830_READ_NORMAL_MODE;
	msm_camera_i2c_write(ov8830_s_ctrl.sensor_i2c_client,
		OV8830_REG_READ_MODE, value, MSM_CAMERA_I2C_BYTE_DATA);
#endif

#if 0
	ov8830_read_lens_info(&ov8830_s_ctrl);
	ov8830_read_vcm_clib(&ov8830_s_ctrl);
#endif

	return rc;
}

static int ov8830_sensor_release(void)
{
	int	rc = 0;
	rc = msm_sensor_release(&ov8830_s_ctrl);
	return rc;
}

static const char *ov8830Vendor = "Omnivision";
static const char *ov8830NAME = "ov8830";
static const char *ov8830Size = "8M";

static ssize_t sensor_vendor_show(struct device *dev,
		struct device_attribute *attr, char *buf)
{
	ssize_t ret = 0;

	sprintf(buf, "%s %s %s\n", ov8830Vendor, ov8830NAME, ov8830Size);
	ret = strlen(buf) + 1;

	return ret;
}

#if 0
static ssize_t lens_info_show(struct device *dev,
  struct device_attribute *attr, char *buf)
{
	ssize_t ret = 0;

	sprintf(buf, "%d\n", lens_info);
	ret = strlen(buf) + 1;

	return ret;
}

static ssize_t vcm_clib_show(struct device *dev,
  struct device_attribute *attr, char *buf)
{
	ssize_t ret = 0;

	sprintf(buf, "%d\n", vcm_clib);
	ret = strlen(buf) + 1;

	return ret;
}

static ssize_t vcm_clib_min_show(struct device *dev,
  struct device_attribute *attr, char *buf)
{
	ssize_t ret = 0;

	sprintf(buf, "%d\n", vcm_clib_min);
	ret = strlen(buf) + 1;

	return ret;
}

static ssize_t vcm_clib_med_show(struct device *dev,
  struct device_attribute *attr, char *buf)
{
	ssize_t ret = 0;

	sprintf(buf, "%d\n", vcm_clib_med);
	ret = strlen(buf) + 1;

	return ret;
}

static ssize_t vcm_clib_max_show(struct device *dev,
  struct device_attribute *attr, char *buf)
{
	ssize_t ret = 0;

	sprintf(buf, "%d\n", vcm_clib_max);
	ret = strlen(buf) + 1;

	return ret;
}
#endif

static DEVICE_ATTR(sensor, 0444, sensor_vendor_show, NULL);

#if 0
static DEVICE_ATTR(lensinfo, 0444, lens_info_show, NULL);
static DEVICE_ATTR(vcmclib, 0444, vcm_clib_show, NULL);
static DEVICE_ATTR(vcmclibmin, 0444, vcm_clib_min_show, NULL);
static DEVICE_ATTR(vcmclibmed, 0444, vcm_clib_med_show, NULL);
static DEVICE_ATTR(vcmclibmax, 0444, vcm_clib_max_show, NULL);
#endif

static struct kobject *android_ov8830;

static int ov8830_sysfs_init(void)
{
	int ret ;
	pr_info("ov8830:kobject creat and add\n");
	android_ov8830 = kobject_create_and_add("android_camera", NULL);
	if (android_ov8830 == NULL) {
		pr_info("ov8830_sysfs_init: subsystem_register " \
		"failed\n");
		ret = -ENOMEM;
		return ret ;
	}
	pr_info("ov8830:sysfs_create_file\n");
	ret = sysfs_create_file(android_ov8830, &dev_attr_sensor.attr);
	if (ret) {
		pr_info("ov8830_sysfs_init: sysfs_create_file " \
		"failed\n");
		kobject_del(android_ov8830);
	}
#if 0
	pr_info("ov8830:sysfs_create_file lensinfo\n");
	ret = sysfs_create_file(android_ov8830, &dev_attr_lensinfo.attr);
	if (ret) {
		pr_info("ov8830_sysfs_init: dev_attr_lensinfo failed\n");
		kobject_del(android_ov8830);
	}
	pr_info("ov8830:sysfs_create_file vcmclib\n");
	ret = sysfs_create_file(android_ov8830, &dev_attr_vcmclib.attr);
	if (ret) {
		pr_info("ov8830_sysfs_init: dev_attr_vcmclib failed\n");
		kobject_del(android_ov8830);
	}
	pr_info("ov8830:sysfs_create_file vcmclibmin\n");
	ret = sysfs_create_file(android_ov8830, &dev_attr_vcmclibmin.attr);
	if (ret) {
		pr_info("ov8830_sysfs_init: dev_attr_vcmclibmin failed\n");
		kobject_del(android_ov8830);
	}
	pr_info("ov8830:sysfs_create_file vcmclibmed\n");
	ret = sysfs_create_file(android_ov8830, &dev_attr_vcmclibmed.attr);
	if (ret) {
		pr_info("ov8830_sysfs_init: dev_attr_vcmclibmed failed\n");
		kobject_del(android_ov8830);
	}
	pr_info("ov8830:sysfs_create_file vcmclibmax\n");
	ret = sysfs_create_file(android_ov8830, &dev_attr_vcmclibmax.attr);
	if (ret) {
		pr_info("ov8830_sysfs_init: dev_attr_vcmclibmax failed\n");
		kobject_del(android_ov8830);
	}
#endif
	return 0 ;
}

static const struct i2c_device_id ov8830_i2c_id[] = {
	{SENSOR_NAME, (kernel_ulong_t)&ov8830_s_ctrl},
	{ }
};

static struct i2c_driver ov8830_i2c_driver = {
	.id_table = ov8830_i2c_id,
	.probe  = msm_sensor_i2c_probe,
	.driver = {
		.name = SENSOR_NAME,
	},
};

static struct msm_camera_i2c_client ov8830_sensor_i2c_client = {
	.addr_type = MSM_CAMERA_I2C_WORD_ADDR,
};

static int ov8830_sensor_v4l2_probe(const struct msm_camera_sensor_info *info,
	struct v4l2_subdev *sdev, struct msm_sensor_ctrl *s)
{
	int rc = -EINVAL;

	rc = msm_sensor_v4l2_probe(&ov8830_s_ctrl, info, sdev, s);

	return rc;
}

int32_t ov8830_power_up(const struct msm_camera_sensor_info *sdata)
{
	int rc;
	pr_info("%s\n", __func__);

	if (sdata->camera_power_on == NULL) {
		pr_err("sensor platform_data didnt register\n");
		return -EIO;
	}

	if (!sdata->use_rawchip) {
		rc = msm_camio_clk_enable(CAMIO_CAM_MCLK_CLK);
		if (rc < 0) {
			pr_err("%s: msm_camio_sensor_clk_on failed:%d\n",
			 __func__, rc);
			goto enable_mclk_failed;
		}
	}

	rc = sdata->camera_power_on();
	if (rc < 0) {
		pr_err("%s failed to enable power\n", __func__);
		goto enable_power_on_failed;
	}

	rc = msm_sensor_power_up(sdata);
	if (rc < 0) {
		pr_err("%s msm_sensor_power_up failed\n", __func__);
		goto enable_sensor_power_up_failed;
	}

	return rc;

enable_sensor_power_up_failed:
	if (sdata->camera_power_off == NULL)
		pr_err("sensor platform_data didnt register\n");
	else
		sdata->camera_power_off();
enable_power_on_failed:
	msm_camio_clk_disable(CAMIO_CAM_MCLK_CLK);
enable_mclk_failed:
	return rc;
}

int32_t ov8830_power_down(const struct msm_camera_sensor_info *sdata)
{
	int rc;
	pr_info("%s\n", __func__);

	if (sdata->camera_power_off == NULL) {
		pr_err("sensor platform_data didnt register\n");
		return -EIO;
	}

	rc = sdata->camera_power_off();
	if (rc < 0)
		pr_err("%s failed to disable power\n", __func__);

	rc = msm_sensor_power_down(sdata);
	if (rc < 0)
		pr_err("%s msm_sensor_power_down failed\n", __func__);

	if (!sdata->use_rawchip) {
		msm_camio_clk_disable(CAMIO_CAM_MCLK_CLK);
		if (rc < 0)
			pr_err("%s: msm_camio_sensor_clk_off failed:%d\n",
				 __func__, rc);
	}

	return rc;
}

static int ov8830_probe(struct platform_device *pdev)
{
	int	rc = 0;

	pr_info("%s\n", __func__);

	rc = msm_sensor_register(pdev, ov8830_sensor_v4l2_probe);
	if(rc >= 0)
		ov8830_sysfs_init();
	return rc;
}

struct platform_driver ov8830_driver = {
	.probe = ov8830_probe,
	.driver = {
		.name = PLATFORM_DRIVER_NAME,
		.owner = THIS_MODULE,
	},
};

static int __init msm_sensor_init_module(void)
{
	pr_info("%s\n", __func__);
	return platform_driver_register(&ov8830_driver);
}

static struct v4l2_subdev_core_ops ov8830_subdev_core_ops;
static struct v4l2_subdev_video_ops ov8830_subdev_video_ops = {
	.enum_mbus_fmt = msm_sensor_v4l2_enum_fmt,
};

static struct v4l2_subdev_ops ov8830_subdev_ops = {
	.core = &ov8830_subdev_core_ops,
	.video  = &ov8830_subdev_video_ops,
};

/*HTC_START*/
#define MAX_FUSE_ID_INFO 17

static int ov8830_read_fuseid(struct sensor_cfg_data *cdata,
	struct msm_sensor_ctrl_t *s_ctrl)
{
#if 1 /* move to ov8830_sensor_probe() */
		unsigned short fuse_id[MAX_FUSE_ID_INFO]={0};
		int count = 0;
		
		struct msm_camera_i2c_client *ov8830_msm_camera_i2c_client = s_ctrl->sensor_i2c_client;
		pr_info("%s: sensor OTP information:\n", __func__);

		msm_camera_i2c_write_b(ov8830_msm_camera_i2c_client, 0x3d84, 0xc0);
		msm_camera_i2c_write_b(ov8830_msm_camera_i2c_client, 0x3d81, 0x01);
		msm_camera_i2c_read_b(ov8830_msm_camera_i2c_client, 0x3d00, &fuse_id[0]);
		msm_camera_i2c_read_b(ov8830_msm_camera_i2c_client, 0x3d01, &fuse_id[1]);
		msm_camera_i2c_read_b(ov8830_msm_camera_i2c_client, 0x3d02, &fuse_id[2]);
		msm_camera_i2c_read_b(ov8830_msm_camera_i2c_client, 0x3d03, &fuse_id[3]);
		msm_camera_i2c_read_b(ov8830_msm_camera_i2c_client, 0x3d04, &fuse_id[4]);
		msm_camera_i2c_read_b(ov8830_msm_camera_i2c_client, 0x3d05, &fuse_id[5]);
		msm_camera_i2c_read_b(ov8830_msm_camera_i2c_client, 0x3d06, &fuse_id[6]);
		msm_camera_i2c_read_b(ov8830_msm_camera_i2c_client, 0x3d07, &fuse_id[7]);
		msm_camera_i2c_read_b(ov8830_msm_camera_i2c_client, 0x3d08, &fuse_id[8]);
		msm_camera_i2c_read_b(ov8830_msm_camera_i2c_client, 0x3d09, &fuse_id[9]);
		msm_camera_i2c_read_b(ov8830_msm_camera_i2c_client, 0x3d0A, &fuse_id[10]);
		msm_camera_i2c_read_b(ov8830_msm_camera_i2c_client, 0x3d0B, &fuse_id[11]);
		msm_camera_i2c_read_b(ov8830_msm_camera_i2c_client, 0x3d0C, &fuse_id[12]);
		msm_camera_i2c_read_b(ov8830_msm_camera_i2c_client, 0x3d0D, &fuse_id[13]);
		msm_camera_i2c_read_b(ov8830_msm_camera_i2c_client, 0x3d0E, &fuse_id[14]);
		msm_camera_i2c_read_b(ov8830_msm_camera_i2c_client, 0x3d0F, &fuse_id[15]);
	
		for (count = 0; count < MAX_FUSE_ID_INFO; count++)
			pr_info("[CAM]Ov8830 Get fuse: fuse_id[%d]: %x\n",
			count, fuse_id[count]);
#endif
	
		pr_info("[CAM]ov8830_i2c_read_fuseid\n");
	
		/* Wafer number */
		cdata->cfg.fuse.fuse_id_word1 =
			(uint32_t) (fuse_id[0]<<16) | (fuse_id[1]<<8) | (fuse_id[2]);
		/* X and Y coordinate */
		cdata->cfg.fuse.fuse_id_word2 = (uint32_t) (fuse_id[3]<<8) | (fuse_id[4]);
		cdata->cfg.fuse.fuse_id_word3 = 0;
		cdata->cfg.fuse.fuse_id_word4 = 0;
	
		pr_info("[CAM] read_fuseid: fuse_id_word = %x %x %x %x\n", cdata->cfg.fuse.fuse_id_word1,
			cdata->cfg.fuse.fuse_id_word2, cdata->cfg.fuse.fuse_id_word3, cdata->cfg.fuse.fuse_id_word4);
		return 0;


}
/* HTC_END*/
static struct msm_sensor_fn_t ov8830_func_tbl = {
	.sensor_start_stream = msm_sensor_start_stream,
	.sensor_stop_stream = msm_sensor_stop_stream,
	.sensor_group_hold_on = msm_sensor_group_hold_on,
	.sensor_group_hold_off = msm_sensor_group_hold_off,
	.sensor_set_fps = msm_sensor_set_fps,
	.sensor_write_exp_gain = msm_sensor_write_exp_gain1,
	.sensor_write_snapshot_exp_gain = msm_sensor_write_exp_gain1,
	.sensor_setting = msm_sensor_setting,
	.sensor_set_sensor_mode = msm_sensor_set_sensor_mode,
	.sensor_mode_init = msm_sensor_mode_init,
	.sensor_get_output_info = msm_sensor_get_output_info,
	.sensor_config = ov8830_sensor_config,
	.sensor_open_init = ov8830_sensor_open_init,
	.sensor_release = ov8830_sensor_release,
	.sensor_power_up = ov8830_power_up,
	.sensor_power_down = ov8830_power_down,
	.sensor_probe = msm_sensor_probe,
	.sensor_i2c_read_fuseid = ov8830_read_fuseid,
};

static struct msm_sensor_reg_t ov8830_regs = {
	.default_data_type = MSM_CAMERA_I2C_BYTE_DATA,
	.start_stream_conf = ov8830_start_settings,
	.start_stream_conf_size = ARRAY_SIZE(ov8830_start_settings),
	.stop_stream_conf = ov8830_stop_settings,
	.stop_stream_conf_size = ARRAY_SIZE(ov8830_stop_settings),
#if 0
	.group_hold_on_conf = ov8830_groupon_settings,
	.group_hold_on_conf_size = ARRAY_SIZE(ov8830_groupon_settings),
	.group_hold_off_conf = ov8830_groupoff_settings,
	.group_hold_off_conf_size =
		ARRAY_SIZE(ov8830_groupoff_settings),
#endif
	.init_settings = &ov8830_init_conf[0],
	.init_size = ARRAY_SIZE(ov8830_init_conf),
	.mode_settings = &ov8830_confs[0],
	.output_settings = &ov8830_dimensions[0],
	.num_conf = ARRAY_SIZE(ov8830_confs),
};

static struct msm_sensor_ctrl_t ov8830_s_ctrl = {
	.msm_sensor_reg = &ov8830_regs,
	.sensor_i2c_client = &ov8830_sensor_i2c_client,
	.sensor_i2c_addr = 0x20,
	.sensor_output_reg_addr = &ov8830_reg_addr,
	.sensor_id_info = &ov8830_id_info,
	.sensor_exp_gain_info = &ov8830_exp_gain_info,
	.cam_mode = MSM_SENSOR_MODE_INVALID,
	.csi_params = &ov8830_csi_params_array[0],
	.msm_sensor_mutex = &ov8830_mut,
	.sensor_i2c_driver = &ov8830_i2c_driver,
	.sensor_v4l2_subdev_info = ov8830_subdev_info,
	.sensor_v4l2_subdev_info_size = ARRAY_SIZE(ov8830_subdev_info),
	.sensor_v4l2_subdev_ops = &ov8830_subdev_ops,
	.func_tbl = &ov8830_func_tbl,
};

module_init(msm_sensor_init_module);
MODULE_DESCRIPTION("Omnivision 8MP Bayer sensor driver");
MODULE_LICENSE("GPL v2");
