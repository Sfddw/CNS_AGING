#pragma once

#ifndef _GOLBAL_DEFINE_
#define _GOLBAL_DEFINE_

/////////////////////////////////////////////////////////////////////////////
// Program Version
/////////////////////////////////////////////////////////////////////////////
#define SW_VERSION					_T("1.4.2_R1")

/////////////////////////////////////////////////////////////////////////////
// Operation Mode
/////////////////////////////////////////////////////////////////////////////
#define MODE_OP					0
#define MODE_PM					1
#define OPERATION_MODE			MODE_PM

/////////////////////////////////////////////////////////////////////////////
// Pattern Path Define
/////////////////////////////////////////////////////////////////////////////
#define PATH_PATTERN_LOGICAL		_T(".\\Pattern\\Logical")
#define PATH_PATTERN_BMP			_T(".\\Pattern\\BMP")
#define PATH_PATTERN_GROUP			_T(".\\Pattern\\PatternGroup")

/////////////////////////////////////////////////////////////////////////////
// Debug Option
/////////////////////////////////////////////////////////////////////////////
#define DEBUG_COMM_LOG				0
#define DEBUG_RECV_COUNT			0
#define DEBUG_GMES_TEST_SERVER		0	// 0: 입력된 서버로 접속  1 : Test서버로 접속
/////////////////////////////////////////////////////////////////////////////
// ORT MAX Group Define
/////////////////////////////////////////////////////////////////////////////
#define MAX_GROUP					6
#define MAX_MAIN					10
#define CH_OF_MAIN					4
#define MAX_CHANNEL					MAX_MAIN*CH_OF_MAIN
#define MAX_IP_NUM					66//60

#define MAX_PATTERN					1000
#define MAX_SCENARIO				10 //20-12-22 시나리오 추가

/////////////////////////////////////////////////////////////////////////////
// SCENARIO INFO Define
/////////////////////////////////////////////////////////////////////////////
#define SCE_MAX_STEP				20

/////////////////////////////////////////////////////////////////////////////
// General Define
/////////////////////////////////////////////////////////////////////////////
#define MLOG_LENGTH					1024*16
#define PACKET_SIZE					1024*64
#define FPGA_BMP_SEND_SIZE			1024//115200//1152*100//8192//16384//8192//4096//1152*100

#define UDP_SOCKET_PORT				50001
#define LOCAL_HOST_IP				_T("127.0.0.1")
#define TOWER_LAMP_IP				_T("192.168.10.100")
#define BROADCAST_ALL				_T("192.168.10.255")

#define OFF							0
#define ON							1

#define CONN						0
#define OPEN						1

#define STOP						0
#define START						1
#define HOLD						2

#define DISABLE						0
#define ENABLE						1

#define NACK						0
#define ACK							1

#define LCM_CH1						0
#define LCM_CH2						1
#define LCM_CH3						2
#define LCM_CH4						3
#define LCM_ALL						4

#define PG_MASTER					0
#define PG_SLAVE					1


#define CH_ENABLE					0
#define CH_DISABLE					1

/////////////////////////////////////////////////////////////////////////////
// COLORREF
/////////////////////////////////////////////////////////////////////////////
#define COLOR_BLACK					RGB(0,0,0)
#define COLOR_WHITE					RGB(255,255,255)
#define COLOR_RED					RGB(255,0,0)
#define COLOR_GREEN					RGB(0,255,0)
#define COLOR_BLUE					RGB(0,0,255)
#define COLOR_YELLOW				RGB(255,255,0)
#define COLOR_CYAN					RGB(0,255,255)
#define COLOR_SKYBLUE				RGB(198,198,255)
#define COLOR_SEABLUE				RGB(21,85,147)
#define COLOR_ORANGE				RGB(245,136,22)
#define COLOR_VERDANT				RGB(116,192,24)
#define COLOR_PINK					RGB(255,192,192)
#define COLOR_MAGENTA				RGB(224,0,224)
#define COLOR_INDIGO				RGB(128,0,255)
#define COLOR_VIOLET				RGB(137,88,154)
#define COLOR_GRAY64				RGB(64,64,64)
#define COLOR_GRAY128				RGB(128,128,128)
#define COLOR_GRAY159				RGB(159,159,159)
#define COLOR_GRAY192				RGB(192,192,192)
#define COLOR_GRAY224				RGB(224,224,224)
#define COLOR_GRAY240				RGB(240,240,240)
#define COLOR_DARK_RED				RGB(255,63,63)
#define COLOR_DARK_GREEN			RGB(63,192,63)
#define COLOR_DARK_BLUE				RGB(63,63,192)
#define COLOR_DARK_ORANGE			RGB(230,160,0)
#define COLOR_DARK_YELLOW			RGB(127,127,32)
#define COLOR_DARK_MAGENTA			RGB(125,100,125)
#define COLOR_DARK_VIOLET			RGB(200,160,160)
#define COLOR_LIGHT_RED				RGB(255,224,224)
#define COLOR_LIGHT_GREEN			RGB(224,255,224)
#define COLOR_LIGHT_BLUE			RGB(224,224,255)
#define COLOR_LIGHT_ORANGE			RGB(255,234,218)
#define COLOR_LIGHT_YELLOW			RGB(192,192,32)
#define COLOR_LIGHT_CYAN			RGB(0,200,184)
#define COLOR_JADEGREEN				RGB(192,220,192)
#define COLOR_JADEBLUE				RGB(0,156,220)
#define COLOR_JADERED				RGB(236,112,112)
#define COLOR_BLUISH				RGB(77, 97, 128)
#define COLOR_N_BLUE				RGB(141,164,206)
#define COLOR_RED_DEP1				RGB(140,140,140)
#define COLOR_PASTEL_PINK			RGB(255,203,205)

#define COLOR_PRIMARY				RGB(13,110,253)
#define COLOR_PRIMARY_DARK			RGB(8,66,152)
#define COLOR_PRIMARY_LIGHT			RGB(110,168,254)
#define COLOR_SECONDARY				RGB(173,181,189)
#define COLOR_INFO					RGB(32,201,151)
#define COLOR_WARNING				RGB(255,193,7)
#define COLOR_SUCCESS				RGB(25,135,84)
#define COLOR_DANGER				RGB(220,53,69)
#define COLOR_BG					RGB(248,249,252)

typedef enum _COLOR_IDX_{
	COLOR_IDX_BLACK=0,
	COLOR_IDX_RED,
	COLOR_IDX_GREEN,
	COLOR_IDX_BLUE,
	COLOR_IDX_YELLOW,
	COLOR_IDX_CYAN,
	COLOR_IDX_SKYBLUE,
	COLOR_IDX_SEABLUE,
	COLOR_IDX_ORANGE,
	COLOR_IDX_VERDANT,
	COLOR_IDX_INDIGO,
	COLOR_IDX_VIOLET,
	COLOR_IDX_LIGHT_RED,
	COLOR_IDX_LIGHT_GREEN,
	COLOR_IDX_LIGHT_BLUE,
	COLOR_IDX_LIGHT_ORANGE,
	COLOR_IDX_LIGHT_YELLOW,
	COLOR_IDX_LIGHT_CYAN,
	COLOR_IDX_GRAY64,
	COLOR_IDX_GRAY128,
	COLOR_IDX_GRAY159,
	COLOR_IDX_GRAY192,
	COLOR_IDX_GRAY224,
	COLOR_IDX_GRAY240,
	COLOR_IDX_PINK,
	COLOR_IDX_JADEGREEN,
	COLOR_IDX_JADEBLUE,
	COLOR_IDX_JADERED,
	COLOR_IDX_BLUISH,
	COLOR_IDX_DARK_RED,
	COLOR_IDX_DARK_GREEN,
	COLOR_IDX_DARK_BLUE,
	COLOR_IDX_DARK_ORANGE,
	COLOR_IDX_DARK_YELLOW,
	COLOR_IDX_DARK_MAGENTA,
	COLOR_IDX_DARK_VIOLET,
	COLOR_IDX_WHITE,
	COLOR_IDX_N_BLUE,
	COLOR_IDX_RED_DEP1,
	COLOR_IDX_PASTEL_PINK,

	COLOR_IDX_PRIMARY,
	COLOR_IDX_PRIMARY_DARK,
	COLOR_IDX_PRIMARY_LIGHT,
	COLOR_IDX_SECONDARY,
	COLOR_IDX_INFO,
	COLOR_IDX_WARNING,
	COLOR_IDX_SUCCESS,
	COLOR_IDX_DANGER,
	COLOR_IDX_BG,

	COLOR_IDX_MAX
};

#define FONT_IDX_MAX			12

/////////////////////////////////////////////////////////////////////////////
// Aging Group Define
/////////////////////////////////////////////////////////////////////////////
#define GROUP_A					0
#define GROUP_B					1
#define GROUP_C					2
#define GROUP_D					3
#define GROUP_E					4
#define GROUP_F					5

#define GROUP_ALL				0xFF

/////////////////////////////////////////////////////////////////////////////
// Tower Lamp Status
/////////////////////////////////////////////////////////////////////////////
#define TOWER_ERROR				0x01
#define TOWER_READY				0x02
#define TOWER_RUNNING			0x04
#define TOWER_COMPLETE			0x08

/////////////////////////////////////////////////////////////////////////////
// DISPLAY MODE Define
/////////////////////////////////////////////////////////////////////////////
#define DISPLAY_VCC				0
#define DISPLAY_VDD				1
#define DISPLAY_VBL				2


/////////////////////////////////////////////////////////////////////////////
// Signal Interface
/////////////////////////////////////////////////////////////////////////////
#define PIXEL_SINGLE			0
#define PIXEL_DUAL				1
#define PIXEL_QUAD				2

/////////////////////////////////////////////////////////////////////////////
// LVDS R/F
/////////////////////////////////////////////////////////////////////////////
#define EDGE_FALLING			0
#define EDGE_RISING				1

/////////////////////////////////////////////////////////////////////////////

/////////////////////////////////////////////////////////////////////////////
// Power Sequence
/////////////////////////////////////////////////////////////////////////////
#define FUSING_OK				0
#define FUSING_NG_PG			1
#define FUSING_NG_PATTERN		2
#define FUSING_NG_BMP			3
#define FUSING_NG_GRP			4
/////////////////////////////////////////////////////////////////////////////
// Aging Pattern Rolling
/////////////////////////////////////////////////////////////////////////////
#define INTERNAL_FW				0
#define EXTERNAL_SW				1

/////////////////////////////////////////////////////////////////////////////
// Aging Pattern Rolling
/////////////////////////////////////////////////////////////////////////////
#define PTN_ROLLING_PC			0
#define PTN_ROLLING_MCU			1

/////////////////////////////////////////////////////////////////////////////
// Aging Running Status
/////////////////////////////////////////////////////////////////////////////
#define AGING_READY				0
#define AGING_RUNNING			1
#define AGING_STOP				2
#define AGING_COMPLETE			3
#define AGING_ERROR				4

/////////////////////////////////////////////////////////////////////////////
// Aging Running Status
/////////////////////////////////////////////////////////////////////////////
#define LIMIT_NONE				0
#define LIMIT_HIGH				1
#define LIMIT_LOW				2
#define CABLE_OPEN				3

#define LIMIT_VCC				0
#define LIMIT_VDD				1
#define LIMIT_VBL				2
#define LIMIT_ICC				3
#define LIMIT_IDD				4
#define LIMIT_IBL				5

/////////////////////////////////////////////////////////////////////////////
// Temperature Read
/////////////////////////////////////////////////////////////////////////////
#define TEMP_POINT				24
#define TEMP_CNT				12

/////////////////////////////////////////////////////////////////////////////
// Voltage/Current Measure Interval
/////////////////////////////////////////////////////////////////////////////
#define TIM1_INTERVAL			100
#define DIO_INTERVAL			1000
#define TEMP_INTERVAL			5000
#define CTIME_INTERVAL			1000
#define ALARM_INTERVAL			1000
#define TLAMP_INTERVAL			300
#define PWRLOG_INTERVAL			60000
#define WORK_RATIO_INTERVAL		5000
#define TIM_1MIN				60000
#define INIT_DLG				1000
#define TIM_1SEC				1000
/////////////////////////////////////////////////////////////////////////////
// Working Ratio Index
/////////////////////////////////////////////////////////////////////////////
#define WORK_RATIO_START		0
#define WORK_RATIO_ING			1
#define WORK_RATIO_END			2

/////////////////////////////////////////////////////////////////////////////
// UDP Protocol Packet
/////////////////////////////////////////////////////////////////////////////
#define PACKET_MAX_LEN			(1024*65)	// 순수 Data가 최대 64KByte이다.
#define PTN_GROUP_PAGE_LEN		(1024*2)
#define ACK_WAIT_TIME			3000
#define SEND_SINGLE				0
#define SEND_ALL				1
#define PACKET_STX				0x02
#define PACKET_ETX				0x03

#define TARGET_PC				0xA1		// PC
#define TARGET_CTRL				0xA2		// Main Board
#define TARGET_IF				0xA3		// IF
#define TARGET_GRP_CTRL			0xA4		// Group Control Board
#define TARGET_DIO				0xA9		// DIO Board

#define PACKET_PT_SOURCE		1
#define PACKET_PT_DEST			3
#define PACKET_PT_ID			5
#define PACKET_PT_CMD			7
#define PACKET_PT_LEN			9
#define PACKET_PT_RET			13
#define PACKET_PT_CH			14
#define PACKET_PT_DATA			14



/////////////////////////////////////////////////////////////////////////////
// Command Packet
/////////////////////////////////////////////////////////////////////////////
#define CMD_DIO_OUTPUT					0x02	// DIO Board Output
#define CMD_DIO_INPUT					0x03	// DIO Board Input

#define CMD_SET_PGINFO					0x10
#define CMD_SET_PG_BMPPATTERN			0x12
#define CMD_SET_PG_BMP_WRITE_ADDR		0x1A
#define CMD_SET_PG_BMP_READ_ADDR		0x1B
#define CMD_SET_PG_BMP_DONE_CHECK		0x1C
#define CMD_SET_PG_BMP_DOWNLOAD_TARGET	0x1D
#define CMD_SET_BMP_DDR_INIT			0x1E

#define CMD_SET_LAMP_STATUS				0x20

#define CMD_SET_FUSINGSYSTEMINFO		0xA0
#define CMD_SET_FUSING_GRP_CTRL_INFO	0xA1
#define CMD_GET_OPEN_CHECK				0xA5
#define CMD_SET_CH_ENABLE_DISABLE		0xA6
#define CMD_SET_SSA_START_STOP			0xA9
#define CMD_SET_ENABLE_CHANNEL			0xAA
#define CMD_GET_AGINGSTATUS				0xAB
#define CMD_SET_POWERSEQUENCEONOFF		0xAC
#define CMD_SET_AGINGINFO				0xAE
#define CMD_SET_AGINGSTARTSTOP			0xAF

#define CMD_SET_POWER					0xBA
#define CMD_GET_READ_ADC				0xBB
#define CMD_SET_ERASE_CAL_DATA			0xBC
#define CMD_GET_ALLPOWERMEASURE			0xBD
#define CMD_SET_CAL_VOLTAGE				0xBE
#define CMD_SET_CAL_CURRENT				0xBF

#define CMD_GET_ARE_YOU_READY			0xC0
#define CMD_SET_ETH_RECONNECT_TIME		0xC1

#define CMD_BOOTCODE_DOWNLOAD			0xF0	// CTRL Firmware Data Download Packet
#define CMD_BOOTCODE_COMPLETE			0xF2	// CTRL Firmware Data Download Complete
#define CMD_GOTOBOOT_DSECTION			0xF3	// CTRL Jump to Firmware Download Section
#define CMD_GOTOBOOT_USECTION			0xF4	// CTRL Jump to Firmware Upload Section
#define CMD_GET_FW_VERSION				0xFE	// Firmware Version Read

#define CMD_TIME_OUT					0xFF
/////////////////////////////////////////////////////////////////////////////
// Macro Define
/////////////////////////////////////////////////////////////////////////////
#define round(a) ( int ) ( a + .5 )

#define DLG_LEFT_OFFSET	10

/////////////////////////////////////////////////////////////////////////////
// Tower Lamp Status
/////////////////////////////////////////////////////////////////////////////
#define LAMP_RED				0x01
#define LAMP_YELLOW				0x02
#define LAMP_GREEN				0x04
#define LAMP_BUZZER				0x08


#define DI_HEATER_A				0x01
#define DI_BLOWER_A				0x02
#define DI_DAMP_A				0x04
#define DI_OTC_A				0x08
#define DI_HEATER_B				0x10
#define DI_BLOWER_B				0x20
#define DI_DAMP_B				0x40
#define DI_OTC_B				0x80

#define DI_SMOKE				0x01
#define DI_TOTAL				0x02
#define DI_EMO					0x04
#define DI_DOOR1				0x08
#define DI_DOOR2				0x10
#define DI_DOOR3				0x20
#define DI_DOOR4				0x40
#define DI_DOOR5				0x80

#define DI_DOOR6				0x01
#define DI_DOOR7				0x02
#define DI_DOOR8				0x04



#define GRP_BOARD_IP			61

//#define WM_ETH_TCP_RECEIVE		(WM_USER+200)

#define BMP_TARGET_SLAVE		1
#define BMP_TARGET_MASTER		2

/////////////////////////////////////////////////////////////////////////////
// ALARM Set Define
/////////////////////////////////////////////////////////////////////////////
#define MAX_ALARM				5

#endif