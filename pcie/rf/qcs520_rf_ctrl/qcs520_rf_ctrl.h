#ifndef __QCS520_RF_CTRL_H__
#define __QCS520_RF_CTRL_H__

#include <stdint.h>

#define C_REG_COUNT 32
#define C_REG_BIT_WIDTH 3
#define C_TOTAL_BIT_WIDTH (C_REG_COUNT * C_REG_BIT_WIDTH)

#define C_CLK_SOURCE_ATTEN_STEP 0.25
#define C_CLK_SOURCE_ATTEN_MAX_VALUE 0x7f

#define C_RF_CARD_0_BASEADDR 0x80010000
#define C_RF_CARD_1_BASEADDR 0x80011000

#define C_DATA_LATCH_OFFSET_ADDR (0 * 4)

#define C_DATA_0_OFFSET_ADDR (3 * 4)
#define C_DATA_1_OFFSET_ADDR (2 * 4)
#define C_DATA_2_OFFSET_ADDR (1 * 4)

#define C_MAIN_CLK_CTRL_PUBLIC_CMD 0x00
#define C_CHAIN_CTRL_PUBLIC_CMD 0x01
#define C_PWR_CTRL_PUBLIC_CMD 0x10

#define C_RF_FREQ_MAX_HZ 18000000000ULL

/* 频率规划参数，单位Hz */
#define C_RF_IF_FREQ 2500000000ULL
#define C_RF_LO1_FREQ_NORMAL 20000000000ULL
#define C_RF_LO1_FREQ_CH6 14500000000ULL

/* CH0直通频率范围 */
#define C_RF_CH0_MIN_FREQ 0ULL
#define C_RF_CH0_MAX_FREQ 3800000000ULL

/* 混频通路频率边界 */
#define C_RF_CH1_MAX_FREQ 4500000000ULL
#define C_RF_CH2_MAX_FREQ 6500000000ULL
#define C_RF_CH3_MAX_FREQ 10000000000ULL
#define C_RF_CH4_MAX_FREQ 13000000000ULL
#define C_RF_CH5_MAX_FREQ 14500000000ULL
#define C_RF_CH6_MAX_FREQ 18000000000ULL

/* 链路类型 */
#define C_RF_SOURCE_MIX 0
#define C_RF_SOURCE_DIRECT 1

/* 衰减步进 */
#define C_RF_MIX_ATTEN_STEP 0.5f
#define C_RF_DIRECT_ATTEN_STEP 0.25f

/******************* 控制帧定义 *******************/
// 分别定义控制帧在96Bit中的起始Bit\控制帧有效宽度, 以计算在整个96Bit帧中的相对位置
#define C_PWR_FRAME_START_BIT 0
#define C_PWR_FRAME_WIDTH 8
#define C_CLK_FRAME_START_BIT 0
#define C_CLK_FRAME_WIDTH 16
#define C_CHAIN_FRAME_START_BIT 0
#define C_CHAIN_FRAME_WIDTH 96

// 所有起始Bit相对固定96Bit而言
/******************* 控制位定义 *******************/
#define C_PWR_CMD_START_BIT 6
#define C_PWR_CMD_BIT_WIDTH 2
#define C_PWR_CTRL_START_BIT 5
#define C_PWR_CTRL_BIT_WIDTH 1

#define C_CLK_DIVITION_START_BIT 0
#define C_CLK_DIVITION_BIT_WIDTH 6
#define C_CLK_ATTEN_START_BIT 6
#define C_CLK_ATTEN_BIT_WIDTH 7
#define C_CLK_SEL_START_BIT 13
#define C_CLK_SEL_BIT_WIDTH 1
#define C_CLK_CMD_START_BIT 14
#define C_CLK_CMD_BIT_WIDTH 2

#define C_CHAIN_ATTTEN_START_BIT 0
#define C_CHAIN_ATTTEN_BIT_WIDTH 7
#define C_CHAIN_SOURCE_SEL_START_BIT 7
#define C_CHAIN_SOURCE_SEL_BIT_WIDTH 1
#define C_CHANN_L02_IN_VAL_START_BIT 8
#define C_CHANN_L02_IN_VAL_BIT_WIDTH 32
#define C_CHANN_L01_IN_VAL_START_BIT 40
#define C_CHANN_L01_IN_VAL_BIT_WIDTH 32
#define C_CHAIN_RESERVED_START_BIT 72
#define C_CHAIN_RESERVED_BIT_WIDTH 4
#define C_CHAIN_RF_SW_CTRL_14_17_START_BIT 76
#define C_CHAIN_RF_SW_CTRL_14_17_BIT_WIDTH 4
#define C_CHAIN_RF_SW_CTRL_6_13_START_BIT 80
#define C_CHAIN_RF_SW_CTRL_6_13_BIT_WIDTH 8
#define C_CHAIN_RF_SW_CTRL_1_5_START_BIT 88
#define C_CHAIN_RF_SW_CTRL_1_5_BIT_WIDTH 5
#define C_CHAIN_CHANNEL_SEL_START_BIT 93
#define C_CHAIN_CHANNEL_SEL_BIT_WIDTH 1
#define C_CHAIN_CMD_START_BIT 94
#define C_CHAIN_CMD_BIT_WIDTH 2

/**
 * 	输出关闭	CH0（直通）	CH1[1GHz~4.5GHz）	CH2[4.5GHz~6.5GHz）	CH3[6.5GHz~10GHz）	CH4[10GHz~13GHz）	CH5[13GHz~14.5GHz）	CH6[14.5GHz~18GHz）
SW_CTRL1	0	1	0	0	0	0	0	0
SW_CTRL2	0	1	1	1	1	1	1	0
SW_CTRL3	0	0	0	0	0	0	0	1
SW_CTRL4	0	0	1	1	0	1	1	1
SW_CTRL5	0	0	0	0	1	0	1	0
SW_CTRL6	0	0	1	1	0	0	1	0
SW_CTRL7	0	0	0	1	0	0	0	0
SW_CTRL8	0	0	1	0	0	0	0	0
SW_CTRL9	0	0	0	0	0	1	1	0
SW_CTRL10	0	0	1	1	1	1	0	0
SW_CTRL11	0	0	0	0	1	0	0	1
SW_CTRL12	0	0	0	0	0	1	1	1
SW_CTRL13	0	0	0	0	0	0	0	0
SW_CTRL14	0	0	1	0	0	0	0	0
SW_CTRL15	0	0	1	0	1	0	0	1
SW_CTRL16	0	0	1	0	0	1	1	1
SW_CTRL17	0	0	0	1	1	1	1	1
LO1		20GHz	20GHz	20GHz	20GHz	20GHz	20GHz	14.5GHz
LO2		20GHz	9.25GHz~11GHz 	11GHz~12GHz 	12GHz~13.75GHz 	13.75GHz~15.25GHz 	15.25GHz~16GHz 	13.25GHz~15GHz
DAC输出		0~3.8GHz	2.5GHz	2.5GHz	2.5GHz	2.5GHz	2.5GHz	2.5GHz
 */

void rf_pwr_ctrl_reg_val_gen(uint8_t en, uint32_t *regVal);

void rf_clk_ctrl_reg_val_gen(uint32_t clkSel, float clkIn, uint32_t *regVal);
int rf_link_ctrl_reg_val_gen(uint8_t channel,
                             uint64_t rfOutFreqHz,
                             float attenDb,
                             uint32_t *regVal,
                             uint64_t *dacOutFreqHz);
int rf_link_output_close_reg_val_gen(uint8_t channel,
                                     uint32_t *regVal);
#endif
