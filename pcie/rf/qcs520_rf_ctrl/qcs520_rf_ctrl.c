#include <stdio.h>
#include "./qcs520_rf_ctrl.h"
#include "../../../lib/include/platform_log/platform_log.h"

/*
 * 射频开关配置表
 *
 * 行：OFF、CH0、CH1、CH2、CH3、CH4、CH5、CH6
 * 列：SW_CTRL1 ~ SW_CTRL17
 */
static const uint8_t C_RF_SW_TABLE[8][17] =
    {
        /* OFF */
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},

        /* CH0 */
        {1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},

        /* CH1 */
        {0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 0, 0, 1, 1, 1, 0},

        /* CH2 */
        {0, 1, 0, 1, 0, 1, 1, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1},

        /* CH3 */
        {0, 1, 0, 0, 1, 0, 0, 0, 0, 1, 1, 0, 0, 0, 1, 0, 1},

        /* CH4 */
        {0, 1, 0, 1, 0, 0, 0, 0, 1, 1, 0, 1, 0, 0, 0, 1, 1},

        /* CH5 */
        {0, 1, 0, 1, 1, 1, 0, 0, 1, 0, 0, 1, 0, 0, 0, 1, 1},

        /* CH6 */
        {0, 0, 1, 1, 0, 0, 0, 0, 0, 0, 1, 1, 0, 0, 1, 1, 1}};

/**
 * @brief 频率转换为32bit频率字
 *
 * 频率字 = round(freqHz * 5 / 128)
 */
static inline uint32_t rf_freq_word_gen(uint64_t freqHz)
{
    return (uint32_t)((freqHz * 5ULL + 64ULL) / 128ULL);
}

/**
 * @brief 射频开关字段位序转换
 *
 * @param value     原始开关值
 * @param width     字段位宽
 * @param reverse   0:保持原顺序，1:倒序
 *
 * @return 转换后的开关值
 */
static uint32_t rf_switch_bit_order(uint32_t value,
                                    uint32_t width,
                                    uint8_t reverse)
{
    uint32_t result = 0;
    uint32_t i;
    if (width == 0 || width > 32)
        return 0;
    /* 不需要倒序 */
    if (!reverse)
    {
        if (width == 32)
            return value;

        return value & ((UINT32_C(1) << width) - 1);
    }
    /* 按字段位宽逐位倒序 */
    for (i = 0; i < width; i++)
    {
        result <<= 1;
        result |= (value >> i) & 0x01U;
    }
    return result;
}

/**
 * @brief 衰减值转换为衰减码
 *
 * @param attenDb 衰减值，单位dB
 * @param step 衰减步进
 * @param maxCode 最大衰减码
 * @param code 输出衰减码
 *
 * @return 0成功，-1失败
 */
static int rf_atten_code_gen(float attenDb,
                             float step,
                             uint32_t maxCode,
                             uint32_t *code)
{
    float rawCode;
    uint32_t result;

    if (code == NULL || attenDb < 0.0f)
        return -1;

    rawCode = attenDb / step;

    if (rawCode > (float)maxCode + 0.001f)
        return -1;

    result = (uint32_t)(rawCode + 0.5f);

    /* 检查是否符合衰减步进 */
    if ((rawCode - (float)result > 0.001f) ||
        ((float)result - rawCode > 0.001f))
        return -1;

    *code = result;

    return 0;
}

/**
 * @brief 根据射频通路生成三组开关控制值
 *
 * @param route       通路编号：0=OFF，1=CH0，...，7=CH6
 * @param reverse     是否对三组开关字段倒序
 * @param sw1_5       SW_CTRL1~5
 * @param sw6_13      SW_CTRL6~13
 * @param sw14_17     SW_CTRL14~17
 */
static void rf_switch_ctrl_gen(uint32_t route,
                               uint8_t reverse,
                               uint32_t *sw1_5,
                               uint32_t *sw6_13,
                               uint32_t *sw14_17)
{
    uint32_t i;
    uint32_t value1 = 0;
    uint32_t value2 = 0;
    uint32_t value3 = 0;

    if (route >= 8 ||
        sw1_5 == NULL ||
        sw6_13 == NULL ||
        sw14_17 == NULL)
        return;
    /* 按SW1 -> SW5自然顺序构建 */
    for (i = 0; i < 5; i++)
        value1 = (value1 << 1) | C_RF_SW_TABLE[route][i];
    /* 按SW6 -> SW13自然顺序构建 */
    for (i = 0; i < 8; i++)
        value2 = (value2 << 1) | C_RF_SW_TABLE[route][i + 5];
    /* 按SW14 -> SW17自然顺序构建 */
    for (i = 0; i < 4; i++)
        value3 = (value3 << 1) | C_RF_SW_TABLE[route][i + 13];
    /* 三组字段分别执行倒序 */
    *sw1_5 = rf_switch_bit_order(value1, 5, reverse);
    *sw6_13 = rf_switch_bit_order(value2, 8, reverse);
    *sw14_17 = rf_switch_bit_order(value3, 4, reverse);
}

/**
 * @brief 96bit数据打包，字段位置直接使用协议Bit编号
 *
 * @param reg          输出数组 reg[0]=addr3, reg[1]=addr2, reg[2]=addr1
 * @param val          待写入字段值
 * @param frame_start  控制帧在96bit发送流中的起始位置
 * @param frame_width  控制帧总位宽
 * @param start_bit    协议中的字段起始Bit（LSB编号）
 * @param bit_width    字段位宽
 *
 * @return 0成功，-1参数错误
 */
static inline int C_96BIT_PACK(uint32_t reg[3],
                               uint32_t val,
                               uint32_t frame_start,
                               uint32_t frame_width,
                               uint32_t start_bit,
                               uint32_t bit_width)
{
    uint32_t i;
    uint32_t global_start;
    uint32_t reg_idx;
    uint32_t local_bit;
    uint32_t src_bit;
    uint32_t mask;

    /* 参数检查 */
    if ((reg == NULL) ||
        (frame_width == 0) ||
        (frame_width > 96) ||
        (bit_width == 0) ||
        (bit_width > 32) ||
        (frame_start >= 96) ||
        (frame_width > 96 - frame_start) ||
        (start_bit >= frame_width) ||
        (bit_width > frame_width - start_bit))
    {
        return -1;
    }

    /*
     * 将协议LSB编号转换为MSB-first全局坐标
     *
     * 公式：
     * global_start = frame_start + frame_width
     *                - start_bit - bit_width
     */
    global_start = frame_start + frame_width - start_bit - bit_width;

    for (i = 0; i < bit_width; i++)
    {
        /* 计算对应的寄存器 */
        reg_idx = (global_start + i) / 32;

        /* 计算寄存器内部Bit位置 */
        local_bit = 31 - ((global_start + i) % 32);

        /* 输入数据按照MSB优先映射 */
        src_bit = bit_width - 1 - i;

        mask = UINT32_C(1) << local_bit;

        /* 清除原位置 */
        reg[reg_idx] &= ~mask;

        /* 写入新数据 */
        if ((val >> src_bit) & 1U)
        {
            reg[reg_idx] |= mask;
        }
    }

    return 0;
}

/**
 * @brief 构建射频前端电源控制寄存器值
 *
 * @param en      电源使能：1=开启，0=关闭
 * @param regVal  输出寄存器值，3个uint32_t
 *
 * 说明：
 * 此函数只负责卡件电源上电/下电，不负责关闭射频输出通路。
 * 射频输出通路关闭请调用 rf_link_output_close_reg_val_gen()。
 */
void rf_pwr_ctrl_reg_val_gen(uint8_t en, uint32_t *regVal)
{
    if (regVal == NULL)
        return;

    regVal[0] = 0;
    regVal[1] = 0;
    regVal[2] = 0;

    if (C_96BIT_PACK(regVal,
                     C_PWR_CTRL_PUBLIC_CMD,
                     C_PWR_FRAME_START_BIT,
                     C_PWR_FRAME_WIDTH,
                     C_PWR_CMD_START_BIT,
                     C_PWR_CMD_BIT_WIDTH) != 0 ||
        C_96BIT_PACK(regVal,
                     en ? 1U : 0U,
                     C_PWR_FRAME_START_BIT,
                     C_PWR_FRAME_WIDTH,
                     C_PWR_CTRL_START_BIT,
                     C_PWR_CTRL_BIT_WIDTH) != 0)
    {
        P_LOG_ERROR("Failed to generate RF power control frame");
        return;
    }

    P_LOG_DEBUG("Set rf pwr ctrl reg val[] = %#x, %#x, %#x",
                regVal[2], regVal[1], regVal[0]);
}

/**
 * @brief 构建射频前端主时钟控制寄存器值
 *
 * @param clkSel 时钟选择 0:内部差分时钟;1:外部SMA时钟;
 * @param clkIn 时钟源频率(单位MHz) 最终通过分频系数调整, 将时钟分频至10MHz
 * @param regVal 生成的寄存器值
 */
void rf_clk_ctrl_reg_val_gen(uint32_t clkSel, float clkIn, uint32_t *regVal)
{
#define C_FINAL_CLK 10e6
    if (regVal == NULL)
        return;
    P_LOG_DEBUG("Clk source sel:%d--%s", clkSel, (clkSel == 0) ? "Internel LVDS" : "Externel LVDS");
    float divitonOirginal = clkIn / C_FINAL_CLK;
    uint32_t divition = (uint32_t)divitonOirginal;
    if (divition > 32)
    {
        P_LOG_ERROR("Clk source freq:%fMHz, original divition:%f, final divition:%d, out of range", clkIn, divitonOirginal, divition);
        return;
    }
    uint32_t attentmp = 0;
    if (divition >= 1 && divition <= 6)
        attentmp = 16;
    else if (divition >= 7 && divition <= 12)
        attentmp = 10;
    else if (divition >= 13 && divition <= 20)
        attentmp = 5;
    else if (divition >= 21 && divition <= 32)
        attentmp = 0;
    else
    {
        P_LOG_ERROR("Clk source freq:%fMHz, original divition:%f, final divition:%d, out of range", clkIn, divitonOirginal, divition);
        return;
    }
    uint32_t attenValue = (uint32_t)(attentmp / C_CLK_SOURCE_ATTEN_STEP);
    P_LOG_DEBUG("Clk source freq:%fMHz, original divition:%f, final divition:%d, atten:%d, attenVal:%d",
                clkIn, divitonOirginal, divition, attentmp, attenValue);

    C_96BIT_PACK(regVal, divition, C_CLK_FRAME_START_BIT,
                 C_CLK_FRAME_WIDTH, C_CLK_DIVITION_START_BIT, C_CLK_DIVITION_BIT_WIDTH);
    C_96BIT_PACK(regVal, attenValue, C_CLK_FRAME_START_BIT,
                 C_CLK_FRAME_WIDTH, C_CLK_ATTEN_START_BIT, C_CLK_ATTEN_BIT_WIDTH);
    C_96BIT_PACK(regVal, clkSel, C_CLK_FRAME_START_BIT,
                 C_CLK_FRAME_WIDTH, C_CLK_SEL_START_BIT, C_CLK_SEL_BIT_WIDTH);
    C_96BIT_PACK(regVal, C_MAIN_CLK_CTRL_PUBLIC_CMD, C_CLK_FRAME_START_BIT,
                 C_CLK_FRAME_WIDTH, C_CLK_CMD_START_BIT, C_CLK_CMD_BIT_WIDTH);
    P_LOG_DEBUG("Set rf clk ctrl reg val[] = %#x, %#x, %#x", regVal[2], regVal[1], regVal[0]);
}

/**
 * @brief 构建射频前端链路控制寄存器值
 *
 * @param channel     物理通道选择 0:通道1，1:通道2
 * @param rfOutFreqHz 目标射频输出频率，单位Hz
 * @param attenDb     目标衰减，单位dB
 * @param regVal        输出寄存器值，3个uint32_t
 * @param dacOutFreqHz  输出DAC应设置的频率，单位Hz
 *
 * DAC输出规则：
 * 1. OFF：0Hz
 * 2. CH0直通：DAC输出目标RF频率
 * 3. CH1~CH6混频：DAC输出固定IF=2.5GHz
 *
 * @return 0:成功，-1:失败
 *
 * 自动完成：
 * 1. 根据目标频率选择CH0~CH6
 * 2. 自动配置17路射频开关
 * 3. 自动计算LO1、LO2频率字
 * 4. 自动计算链路衰减码
 * 5. 生成96bit控制帧
 */
int rf_link_ctrl_reg_val_gen(uint8_t channel,
                             uint64_t rfOutFreqHz,
                             float attenDb,
                             uint32_t *regVal,
                             uint64_t *dacOutFreqHz)
{
    uint32_t tempReg[3] = {0};

    uint32_t route = 0;
    uint32_t sourceSel = C_RF_SOURCE_MIX;

    uint32_t sw1_5 = 0;
    uint32_t sw6_13 = 0;
    uint32_t sw14_17 = 0;

    uint32_t lo1Word = 0;
    uint32_t lo2Word = 0;
    uint32_t attenCode = 0;

    uint64_t lo1FreqHz = 0;
    uint64_t lo2FreqHz = 0;

    uint64_t lo2Numerator = 0;
    uint64_t dacFreqTempHz = 0;

    /* 参数检查 */
    if (regVal == NULL ||
        dacOutFreqHz == NULL ||
        channel > 1 ||
        rfOutFreqHz >= C_RF_FREQ_MAX_HZ ||
        attenDb < 0.0f)
    {
        P_LOG_ERROR("Invalid RF link parameters");
        return -1;
    }

    /* 默认DAC输出为0，成功完成频率规划后再赋最终值 */
    *dacOutFreqHz = 0;

    /* ========================================================
     * 1. 根据输出频率选择射频通路
     * ======================================================== */

    if (rfOutFreqHz == 0)
        route = 0;
    else if (rfOutFreqHz <= 1000000000ULL)
    {
        route = 1;
        sourceSel = C_RF_SOURCE_DIRECT;
    }
    else if (rfOutFreqHz < 4500000000ULL)
        route = 2;
    else if (rfOutFreqHz < 6500000000ULL)
        route = 3;
    else if (rfOutFreqHz < 10000000000ULL)
        route = 4;
    else if (rfOutFreqHz < 13000000000ULL)
        route = 5;
    else if (rfOutFreqHz < 14500000000ULL)
        route = 6;
    else
        route = 7;

    /* ========================================================
     * 2. 自动计算LO1、LO2频率
     * ======================================================== */

    if (route == 1)
    {
        /*
         * CH0：直通模式
         * 按照链路表，LO1=0GHz，LO2=0GHz
         * DAC直接输出目标RF频率
         */
        lo1FreqHz = 0;
        lo2FreqHz = 0;
        dacFreqTempHz = rfOutFreqHz;
    }
    else if (route >= 2 && route <= 7)
    {
        /* CH1~CH5：LO1=20GHz；CH6：LO1=14.5GHz */
        lo1FreqHz = (route == 7) ? 14500000000ULL : 20000000000ULL;

        /* RFOUT = 2*LO2 - (LO1 - IF) */
        lo2Numerator = rfOutFreqHz +
                       lo1FreqHz -
                       2500000000ULL;

        lo2FreqHz = (lo2Numerator + 1ULL) / 2ULL;

        /* CH1~CH6混频模式：DAC固定输出2.5GHz中频 */
        dacFreqTempHz = 2500000000ULL;
    }

    /* OFF模式下DAC输出保持0Hz */
    if (route == 0)
        dacFreqTempHz = 0ULL;

    /* 统一转换成协议规定的32bit频率字 */
    lo1Word = rf_freq_word_gen(lo1FreqHz);
    lo2Word = rf_freq_word_gen(lo2FreqHz);

    /* ========================================================
     * 3. 计算衰减码
     * ======================================================== */

    if (route == 0)
    {
        attenCode = 0;
    }
    else if (sourceSel == C_RF_SOURCE_DIRECT)
    {
        /* CH0：0.25dB步进，7bit */
        if (rf_atten_code_gen(attenDb,
                              C_RF_DIRECT_ATTEN_STEP,
                              127,
                              &attenCode) != 0)
        {
            P_LOG_ERROR("Direct attenuation invalid: %f dB",
                        attenDb);
            return -1;
        }
    }
    else
    {
        /* CH1~CH6：0.5dB步进，6bit */
        if (rf_atten_code_gen(attenDb,
                              C_RF_MIX_ATTEN_STEP,
                              63,
                              &attenCode) != 0)
        {
            P_LOG_ERROR("Mix attenuation invalid: %f dB",
                        attenDb);
            return -1;
        }
    }

    /* ========================================================
     * 4. 生成17路射频开关控制值
     * ======================================================== */

    rf_switch_ctrl_gen(route,
                       1, /* 1:三组字段分别倒序 */
                       &sw1_5,
                       &sw6_13,
                       &sw14_17);

    /* ========================================================
     * 5. 打包96bit链路控制帧
     * ======================================================== */

    /* 命令：01 */
    C_96BIT_PACK(tempReg,
                 C_CHAIN_CTRL_PUBLIC_CMD,
                 0, 96,
                 C_CHAIN_CMD_START_BIT,
                 C_CHAIN_CMD_BIT_WIDTH);

    /* 物理通道选择 */
    C_96BIT_PACK(tempReg,
                 channel,
                 0, 96,
                 C_CHAIN_CHANNEL_SEL_START_BIT,
                 C_CHAIN_CHANNEL_SEL_BIT_WIDTH);

    /* SW_CTRL1~SW_CTRL5 */
    C_96BIT_PACK(tempReg,
                 sw1_5,
                 0, 96,
                 C_CHAIN_RF_SW_CTRL_1_5_START_BIT,
                 C_CHAIN_RF_SW_CTRL_1_5_BIT_WIDTH);

    /* SW_CTRL6~SW_CTRL13 */
    C_96BIT_PACK(tempReg,
                 sw6_13,
                 0, 96,
                 C_CHAIN_RF_SW_CTRL_6_13_START_BIT,
                 C_CHAIN_RF_SW_CTRL_6_13_BIT_WIDTH);

    /* SW_CTRL14~SW_CTRL17 */
    C_96BIT_PACK(tempReg,
                 sw14_17,
                 0, 96,
                 C_CHAIN_RF_SW_CTRL_14_17_START_BIT,
                 C_CHAIN_RF_SW_CTRL_14_17_BIT_WIDTH);

    /* 保留位 */
    C_96BIT_PACK(tempReg,
                 0,
                 0, 96,
                 C_CHAIN_RESERVED_START_BIT,
                 C_CHAIN_RESERVED_BIT_WIDTH);

    /* LO1 */
    C_96BIT_PACK(tempReg,
                 lo1Word,
                 0, 96,
                 C_CHANN_L01_IN_VAL_START_BIT,
                 C_CHANN_L01_IN_VAL_BIT_WIDTH);

    /* LO2 */
    C_96BIT_PACK(tempReg,
                 lo2Word,
                 0, 96,
                 C_CHANN_L02_IN_VAL_START_BIT,
                 C_CHANN_L02_IN_VAL_BIT_WIDTH);

    /* 链路源选择 */
    C_96BIT_PACK(tempReg,
                 sourceSel,
                 0, 96,
                 C_CHAIN_SOURCE_SEL_START_BIT,
                 C_CHAIN_SOURCE_SEL_BIT_WIDTH);

    /* 链路衰减 */
    C_96BIT_PACK(tempReg,
                 attenCode,
                 0, 96,
                 C_CHAIN_ATTTEN_START_BIT,
                 C_CHAIN_ATTTEN_BIT_WIDTH);

    /* ========================================================
     * 6. 输出寄存器数据
     * ======================================================== */

    regVal[0] = tempReg[0];
    regVal[1] = tempReg[1];
    regVal[2] = tempReg[2];

    /* 输出本次链路配置对应的DAC频率，单位Hz */
    *dacOutFreqHz = dacFreqTempHz;

    P_LOG_DEBUG(
        "RF link: channel=%u, route=%u, source=%u",
        channel, route, sourceSel);

    P_LOG_DEBUG(
        "RFOUT=%lluHz, LO1=%lluHz, LO2=%lluHz, DAC=%lluHz",
        (unsigned long long)rfOutFreqHz,
        (unsigned long long)lo1FreqHz,
        (unsigned long long)lo2FreqHz,
        (unsigned long long)*dacOutFreqHz);

    P_LOG_DEBUG(
        "Atten=%fdB, attenCode=%u",
        attenDb, attenCode);

    P_LOG_DEBUG(
        "SW1_5=%#x, SW6_13=%#x, SW14_17=%#x",
        sw1_5, sw6_13, sw14_17);

    P_LOG_DEBUG(
        "Set rf link ctrl reg val[] = %#x, %#x, %#x",
        regVal[2], regVal[1], regVal[0]);

    return 0;
}

/**
 * @brief 生成指定物理通道的射频输出关闭指令
 *
 * @param channel 物理通道选择：0=通道1，1=通道2
 * @param regVal  输出96bit寄存器值，容量3个uint32_t
 *
 * 说明：
 * 1. 该函数只关闭指定通道的射频输出
 * 2. 将SW_CTRL1~SW_CTRL17全部置零。
 * 3. 只保留链路控制命令和物理通道选择字段。
 * 4. 其他字段（保留位、LO1、LO2、源选择、衰减）全部置零。
 *
 * @return 0成功，-1参数错误
 */
int rf_link_output_close_reg_val_gen(uint8_t channel, uint32_t *regVal)
{
    if (regVal == NULL || channel > 1)
    {
        P_LOG_ERROR("Invalid RF output close parameters: channel=%u",
                    channel);
        return -1;
    }

    /* 清空96bit帧，确保所有未使用字段为0 */
    regVal[0] = 0;
    regVal[1] = 0;
    regVal[2] = 0;

    /* 链路控制命令 */
    if (C_96BIT_PACK(regVal,
                     C_CHAIN_CTRL_PUBLIC_CMD,
                     0, 96,
                     C_CHAIN_CMD_START_BIT,
                     C_CHAIN_CMD_BIT_WIDTH) != 0)
    {
        P_LOG_ERROR("Failed to pack RF output close command");
        return -1;
    }

    /* 指定物理通道：0=通道1，1=通道2 */
    if (C_96BIT_PACK(regVal,
                     channel,
                     0, 96,
                     C_CHAIN_CHANNEL_SEL_START_BIT,
                     C_CHAIN_CHANNEL_SEL_BIT_WIDTH) != 0)
    {
        P_LOG_ERROR("Failed to pack RF output close channel");
        return -1;
    }

    /* SW_CTRL1~SW_CTRL5 = 0 */
    if (C_96BIT_PACK(regVal,
                     0,
                     0, 96,
                     C_CHAIN_RF_SW_CTRL_1_5_START_BIT,
                     C_CHAIN_RF_SW_CTRL_1_5_BIT_WIDTH) != 0)
    {
        P_LOG_ERROR("Failed to pack RF SW_CTRL1~5 close value");
        return -1;
    }

    /* SW_CTRL6~SW_CTRL13 = 0 */
    if (C_96BIT_PACK(regVal,
                     0,
                     0, 96,
                     C_CHAIN_RF_SW_CTRL_6_13_START_BIT,
                     C_CHAIN_RF_SW_CTRL_6_13_BIT_WIDTH) != 0)
    {
        P_LOG_ERROR("Failed to pack RF SW_CTRL6~13 close value");
        return -1;
    }

    /* SW_CTRL14~SW_CTRL17 = 0 */
    if (C_96BIT_PACK(regVal,
                     0,
                     0, 96,
                     C_CHAIN_RF_SW_CTRL_14_17_START_BIT,
                     C_CHAIN_RF_SW_CTRL_14_17_BIT_WIDTH) != 0)
    {
        P_LOG_ERROR("Failed to pack RF SW_CTRL14~17 close value");
        return -1;
    }

    P_LOG_DEBUG("RF output close: channel=%u, reg[] = %#x, %#x, %#x",
                channel, regVal[2], regVal[1], regVal[0]);

    return 0;
}
