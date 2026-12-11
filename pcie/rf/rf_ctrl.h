#ifndef __RF_CTRL_H__
#define __RF_CTRL_H__

#include <stdio.h>
#include <stdint.h>

#define C_RF_DA_CH_NUM 4
#define C_RF_AD_CH_NUM 4
#define C_RF_TOTAL_CH_NUM 8

#define C_ATTEN_START_BIT 0
#define C_ATTEN_BIT_WIDTH 8

#define C_CH_SEL_START_BIT 8
#define C_CH_SEL_BIT_WIDTH 8

#define C_LE_SEL_START_BIT 14
#define C_LE_SEL_BIT_WIDTH 1

#define C_CH_EN_START_BIT 15
#define C_CH_EN_BIT_WIDTH 1

// RF开关控制,仅lnqa1021射频前端板使用
#define C_RF_SW_EN_START_BIT 13
#define C_RF_SW_EN_BIT_WIDTH 1

// 一级衰减
#define C_SET_ATTEN_0 0
// 二级衰减
#define C_SET_ATTEN_1 1

#define C_ATTEN_STEP 0.25
#define C_ATTEN_MIN_VAL 10.0f
#define C_STAGE_ATTEN_SET_MAX_VAL 0x7f
#define C_ATTEN_SET_MAX_VAL (uint8_t)(C_STAGE_ATTEN_SET_MAX_VAL * 2)
#define C_ATTEN_SET_MIN_VAL (uint8_t)(C_ATTEN_MIN_VAL / C_ATTEN_STEP)

// 生成指定位宽的掩码
#define C_FIELD_MASK_RAW(bitWidth) ((1 << bitWidth) - 1)
// 生成在寄存器中对齐后的掩码
#define C_FIELD_MASK(start, width) (C_FIELD_MASK_RAW(width) << (start))
// 将val打包到对应的字段
#define C_FIELD_PACK(val, start, width)  (((val) & C_FIELD_MASK_RAW(width)) << (start))
// 从对应字段获取val
#define C_FIELD_UNPACK(reg_val, start, width) (((reg_val) >> (start)) & FIELD_MASK_RAW(width))
// 更新寄存器变量中某一个字段
#define C_FIELD_MODIFY(dst, val, start, width)  \
do {                                          \
    (dst) &= ~C_FIELD_MASK((start), (width));    \
    (dst) |= C_FIELD_PACK((val), (start), (width)); \
} while(0)

#ifdef __cplusplus
extern "C"
{
#endif

void set_ch_atten(uint8_t ch, uint8_t sel, uint8_t attenVal);
// 针对lnqa1021的DAC协议
void set_ch_atten_with_rf_sw(uint8_t ch, uint8_t sel, uint8_t attenVal);
#ifdef __cplusplus
}
#endif

#endif // __RF_CTRL_H__
