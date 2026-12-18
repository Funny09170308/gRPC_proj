#include "qa_func.h"
#include "../pcie_func.h"
#include "../rf/rf_ctrl.h"
#include "../../device_info.h"
#include "../../i2c/io_expand/max7300.h"
#include "../rf/qcs520_rf_ctrl/qcs520_rf_ctrl.h"
#include "../../lib/include/platform_log/platform_log.h"
#include <unistd.h>

static QAUserReg_t s_QAUserRegs;

void QAConfigRegisterInit(void)
{
    s_QAUserRegs.m_soft_trig = C_SLAVE_CARD_PCIE_BASEADDR + 0 * 4;
    s_QAUserRegs.m_trigger_mode = C_SLAVE_CARD_PCIE_BASEADDR + 1 * 4;
    s_QAUserRegs.m_trigger_source = C_SLAVE_CARD_PCIE_BASEADDR + 3 * 4;
    s_QAUserRegs.m_adc_trig_delay_tick = C_SLAVE_CARD_PCIE_BASEADDR + 4 * 4;
    s_QAUserRegs.m_dac_trig_delay_tick = C_SLAVE_CARD_PCIE_BASEADDR + 5 * 4;
    s_QAUserRegs.m_digital_atten = C_SLAVE_CARD_PCIE_BASEADDR + 6 * 4;
    uint8_t index = 0;
    for (uint8_t u8ChIndex = 0; u8ChIndex < DEVICE_QA_OUT_CH_NUM; ++u8ChIndex)
    {
        // DAC参数寄存器配置
        for (index = 0; index < DEVICE_QA_DEMODEULATE_COMPONET_NUM; ++index)
        {
            s_QAUserRegs.m_DAC_config_reg[u8ChIndex].m_dac_en[index] = C_SLAVE_CARD_PCIE_BASEADDR + (DAC_CONFIG_BASE + u8ChIndex * 0x0100 + 0x0000 + index * 0x10) * 4;
            P_LOG_DEBUG("Channel %d DAC ch %d DAC_CFG_REG addr-m_dac_en = %#x", u8ChIndex, index, s_QAUserRegs.m_DAC_config_reg[u8ChIndex].m_dac_en[index]);
            s_QAUserRegs.m_DAC_config_reg[u8ChIndex].m_dac_freq[index] = C_SLAVE_CARD_PCIE_BASEADDR + (DAC_CONFIG_BASE + u8ChIndex * 0x0100 + 0x0002 + index * 0x10) * 4;
            P_LOG_DEBUG("Channel %d DAC ch %d DAC_CFG_REG addr-m_dac_freq = %#x", u8ChIndex, index, s_QAUserRegs.m_DAC_config_reg[u8ChIndex].m_dac_freq[index]);
            s_QAUserRegs.m_DAC_config_reg[u8ChIndex].m_dac_phase[index] = C_SLAVE_CARD_PCIE_BASEADDR + (DAC_CONFIG_BASE + u8ChIndex * 0x0100 + 0x0004 + index * 0x10) * 4;
            P_LOG_DEBUG("Channel %d DAC ch %d DAC_CFG_REG addr-m_dac_phase = %#x", u8ChIndex, index, s_QAUserRegs.m_DAC_config_reg[u8ChIndex].m_dac_phase[index]);
            s_QAUserRegs.m_DAC_config_reg[u8ChIndex].m_dac_amp[index] = C_SLAVE_CARD_PCIE_BASEADDR + (DAC_CONFIG_BASE + u8ChIndex * 0x0100 + 0x0005 + index * 0x10) * 4;
            P_LOG_DEBUG("Channel %d DAC ch %d DAC_CFG_REG addr-m_dac_amp = %#x", u8ChIndex, index, s_QAUserRegs.m_DAC_config_reg[u8ChIndex].m_dac_amp[index]);
        }
        s_QAUserRegs.m_DAC_config_reg[u8ChIndex].m_dac_data_len = C_SLAVE_CARD_PCIE_BASEADDR + (DAC_CONFIG_BASE + u8ChIndex * 0x0100 + 0x0006) * 4;
        P_LOG_DEBUG("Channel %d DAC DAC_CFG_REG addr-m_dac_data_len = %#x", u8ChIndex, s_QAUserRegs.m_DAC_config_reg[u8ChIndex].m_dac_data_len);
        s_QAUserRegs.m_DAC_config_reg[u8ChIndex].m_dac_play_times = C_SLAVE_CARD_PCIE_BASEADDR + (DAC_CONFIG_BASE + u8ChIndex * 0x0100 + 0x0007) * 4;
        P_LOG_DEBUG("Channel %d DAC DAC_CFG_REG addr-m_dac_play_times = %#x", u8ChIndex, s_QAUserRegs.m_DAC_config_reg[u8ChIndex].m_dac_play_times);
        s_QAUserRegs.m_DAC_config_reg[u8ChIndex].m_dac_play_delay = C_SLAVE_CARD_PCIE_BASEADDR + (DAC_CONFIG_BASE + u8ChIndex * 0x0100 + 0x0008) * 4;
        P_LOG_DEBUG("Channel %d DAC DAC_CFG_REG addr-m_dac_play_delay = %#x", u8ChIndex, s_QAUserRegs.m_DAC_config_reg[u8ChIndex].m_dac_play_delay);
        s_QAUserRegs.m_DAC_config_reg[u8ChIndex].m_dac_wait_calc_delay = C_SLAVE_CARD_PCIE_BASEADDR + (DAC_CONFIG_BASE + u8ChIndex * 0x0100 + 0x0009) * 4;
        P_LOG_DEBUG("Channel %d DAC DAC_CFG_REG addr-m_dac_wait_calc_delay = %#x", u8ChIndex, s_QAUserRegs.m_DAC_config_reg[u8ChIndex].m_dac_wait_calc_delay);
        s_QAUserRegs.m_DAC_config_reg[u8ChIndex].m_dac_play_mode = C_SLAVE_CARD_PCIE_BASEADDR + (DAC_CONFIG_BASE + u8ChIndex * 0x0100 + 0x000A) * 4;
        P_LOG_DEBUG("Channel %d DAC DAC_CFG_REG addr-m_dac_play_mode = %#x", u8ChIndex, s_QAUserRegs.m_DAC_config_reg[u8ChIndex].m_dac_play_mode);
        s_QAUserRegs.m_DAC_config_reg[u8ChIndex].m_dac_start_play = C_SLAVE_CARD_PCIE_BASEADDR + (DAC_CONFIG_BASE + u8ChIndex * 0x0100 + 0x000B) * 4;
        P_LOG_DEBUG("Channel %d DAC DAC_CFG_REG addr-m_dac_start_play = %#x", u8ChIndex, s_QAUserRegs.m_DAC_config_reg[u8ChIndex].m_dac_start_play);

        // 解模参数寄存器配置
        for (index = 0; index < DEVICE_QA_DEMODEULATE_COMPONET_NUM; ++index)
        {
            s_QAUserRegs.m_ADC_config_reg[u8ChIndex].m_adc_en[index] = C_SLAVE_CARD_PCIE_BASEADDR + (ADC_CONFIG_BASE + u8ChIndex * 0x0100 + 0x0000 + index * 0x10) * 4;
            P_LOG_DEBUG("Channel %d ADC ch %d ADC_CFG_REG addr-m_adc_en = %#x", u8ChIndex, index, s_QAUserRegs.m_ADC_config_reg[u8ChIndex].m_adc_en[index]);
            s_QAUserRegs.m_ADC_config_reg[u8ChIndex].m_adc_freq[index] = C_SLAVE_CARD_PCIE_BASEADDR + (ADC_CONFIG_BASE + u8ChIndex * 0x0100 + 0x0001 + index * 0x10) * 4;
            P_LOG_DEBUG("Channel %d ADC ch %d ADC_CFG_REG addr-m_adc_freq = %#x", u8ChIndex, index, s_QAUserRegs.m_ADC_config_reg[u8ChIndex].m_adc_freq[index]);
            s_QAUserRegs.m_ADC_config_reg[u8ChIndex].m_adc_phase[index] = C_SLAVE_CARD_PCIE_BASEADDR + (ADC_CONFIG_BASE + u8ChIndex * 0x0100 + 0x0004 + index * 0x10) * 4;
            P_LOG_DEBUG("Channel %d ADC ch %d ADC_CFG_REG addr-m_adc_phase = %#x", u8ChIndex, index, s_QAUserRegs.m_ADC_config_reg[u8ChIndex].m_adc_phase[index]);
        }

        s_QAUserRegs.m_ADC_config_reg[u8ChIndex].m_adc_data_len = C_SLAVE_CARD_PCIE_BASEADDR + (ADC_CONFIG_BASE + u8ChIndex * 0x0100 + 0x0005) * 4;
        P_LOG_DEBUG("Channel %d ADC ADC_CFG_REG addr-m_adc_data_len = %#x", u8ChIndex, s_QAUserRegs.m_ADC_config_reg[u8ChIndex].m_adc_data_len);
        s_QAUserRegs.m_ADC_config_reg[u8ChIndex].m_adc_play_times = C_SLAVE_CARD_PCIE_BASEADDR + (ADC_CONFIG_BASE + u8ChIndex * 0x0100 + 0x0006) * 4;
        P_LOG_DEBUG("Channel %d ADC ADC_CFG_REG addr-m_adc_play_times = %#x", u8ChIndex, s_QAUserRegs.m_ADC_config_reg[u8ChIndex].m_adc_play_times);
        s_QAUserRegs.m_ADC_config_reg[u8ChIndex].m_adc_play_delay = C_SLAVE_CARD_PCIE_BASEADDR + (ADC_CONFIG_BASE + u8ChIndex * 0x0100 + 0x0007) * 4;
        P_LOG_DEBUG("Channel %d ADC ADC_CFG_REG addr-m_adc_play_delay = %#x", u8ChIndex, s_QAUserRegs.m_ADC_config_reg[u8ChIndex].m_adc_play_delay);
        s_QAUserRegs.m_ADC_config_reg[u8ChIndex].m_adc_play_mode = C_SLAVE_CARD_PCIE_BASEADDR + (ADC_CONFIG_BASE + u8ChIndex * 0x0100 + 0x0008) * 4;
        P_LOG_DEBUG("Channel %d ADC ADC_CFG_REG addr-m_adc_play_mode = %#x", u8ChIndex, s_QAUserRegs.m_ADC_config_reg[u8ChIndex].m_adc_play_mode);
        s_QAUserRegs.m_ADC_config_reg[u8ChIndex].m_adc_start_play = C_SLAVE_CARD_PCIE_BASEADDR + (ADC_CONFIG_BASE + u8ChIndex * 0x0100 + 0x0009) * 4;
        P_LOG_DEBUG("Channel %d ADC ADC_CFG_REG addr-m_adc_start_play = %#x", u8ChIndex, s_QAUserRegs.m_ADC_config_reg[u8ChIndex].m_adc_start_play);

        // 直采参数寄存器配置
        s_QAUserRegs.m_sample_config_reg[u8ChIndex].m_sample_start = C_SLAVE_CARD_PCIE_BASEADDR + (ADC_SAMPLE_BASE + u8ChIndex * 0x0010 + 0x0000) * 4;
        P_LOG_DEBUG("Channel %d sample sample_CFG_REG addr-m_sample_start = %#x", u8ChIndex, s_QAUserRegs.m_sample_config_reg[u8ChIndex].m_sample_start);
        s_QAUserRegs.m_sample_config_reg[u8ChIndex].m_sample_mode = C_SLAVE_CARD_PCIE_BASEADDR + (ADC_SAMPLE_BASE + u8ChIndex * 0x0010 + 0x0001) * 4;
        P_LOG_DEBUG("Channel %d sample sample_CFG_REG addr-m_sample_mode = %#x", u8ChIndex, s_QAUserRegs.m_sample_config_reg[u8ChIndex].m_sample_mode);
        s_QAUserRegs.m_sample_config_reg[u8ChIndex].m_sample_length = C_SLAVE_CARD_PCIE_BASEADDR + (ADC_SAMPLE_BASE + u8ChIndex * 0x0010 + 0x0002) * 4;
        P_LOG_DEBUG("Channel %d sample sample_CFG_REG addr-m_sample_length = %#x", u8ChIndex, s_QAUserRegs.m_sample_config_reg[u8ChIndex].m_sample_length);
        s_QAUserRegs.m_sample_config_reg[u8ChIndex].m_sample_delay = C_SLAVE_CARD_PCIE_BASEADDR + (ADC_SAMPLE_BASE + u8ChIndex * 0x0010 + 0x0003) * 4;
        P_LOG_DEBUG("Channel %d sample sample_CFG_REG addr-m_sample_delay = %#x", u8ChIndex, s_QAUserRegs.m_sample_config_reg[u8ChIndex].m_sample_delay);
        s_QAUserRegs.m_sample_config_reg[u8ChIndex].m_sample_num = C_SLAVE_CARD_PCIE_BASEADDR + (ADC_SAMPLE_BASE + u8ChIndex * 0x0010 + 0x0004) * 4;
        P_LOG_DEBUG("Channel %d sample sample_CFG_REG addr-m_sample_num = %#x", u8ChIndex, s_QAUserRegs.m_sample_config_reg[u8ChIndex].m_sample_num);
    }

    s_QAUserRegs.m_device_id = C_SLAVE_CARD_PCIE_BASEADDR + (SYSTEM_CONFIG_BASE + 0x0000) * 4;
    s_QAUserRegs.m_adc_mem_status = C_SLAVE_CARD_PCIE_BASEADDR + STATUS_BASE + 0x0000 * 4;
    s_QAUserRegs.m_adc_corr_status = C_SLAVE_CARD_PCIE_BASEADDR + STATUS_BASE + 0x0001 * 4;
    s_QAUserRegs.m_dac_play_status = C_SLAVE_CARD_PCIE_BASEADDR + STATUS_BASE + 0x0002 * 4;

    s_QAUserRegs.m_adc_data_save_base[0] = 0x1cc0000000;
    s_QAUserRegs.m_adc_data_save_base[1] = 0x1cc2000000;
    s_QAUserRegs.m_adc_data_save_base[2] = 0x1cc4000000;
    s_QAUserRegs.m_adc_data_save_base[3] = 0x1cc6000000;
    s_QAUserRegs.m_adc_decision_res_base[0] = 0x1cc1000000;
    s_QAUserRegs.m_adc_decision_res_base[1] = 0x1cc3000000;
    s_QAUserRegs.m_adc_decision_res_base[2] = 0x1cc5000000;
    s_QAUserRegs.m_adc_decision_res_base[3] = 0x1cc7000000;
    s_QAUserRegs.m_dac_ram_base[0] = 0x1cca000000;
    s_QAUserRegs.m_dac_ram_base[1] = 0x1ccb000000;
    s_QAUserRegs.m_dac_ram_base[2] = 0x1ccc000000;
    s_QAUserRegs.m_dac_ram_base[3] = 0x1ccd000000;

    s_QAUserRegs.m_adc_ddr_base[0] = 0x1c80000000;
    s_QAUserRegs.m_adc_ddr_base[1] = 0x1cc0000000;
    s_QAUserRegs.m_adc_ddr_base[2] = 0x1ce0000000;
    s_QAUserRegs.m_adc_ddr_base[3] = 0x1d10000000;
}

void qa_trigger_source_ctrl(uint32_t logical_ch, uint32_t source)
{
    uint8_t chip_id, local_ch;
    get_qa_out_route(logical_ch, &chip_id, &local_ch);
    P_LOG_DEBUG("Analize physcial ch: %d, to chip: %d, local ch:%d", logical_ch, chip_id, local_ch);

    source = (source == 1) ? 1 : 0;
    P_LOG_DEBUG("QA: set trigger: %s", (source) ? "OUT" : "IN");
    if (1 == source) // 外部触发
    {
        xdma_write_user_space(chip_id, s_QAUserRegs.m_trigger_mode, 0);
        xdma_write_user_space(chip_id, s_QAUserRegs.m_trigger_source, 1);
    }
    else // 软触发
    {
        xdma_write_user_space(chip_id, s_QAUserRegs.m_trigger_mode, 0);
        xdma_write_user_space(chip_id, s_QAUserRegs.m_trigger_source, 0);
    }
}

int dac_localch_to_phych(uint32_t localch)
{
    int phych;
    switch (localch)
    {
    case 1:
        phych = 0;
        break;
    case 2:
        phych = 1;
        break;
    case 3:
        phych = 2;
        break;
    case 4:
        phych = 3;
        break;
#if (DEVICE_QA_OUT_CH_NUM == BOARD_QA_OUT_8CH_CHANNEL_NUM)
    case 5:
        phych = 4;
        break;
    case 6:
        phych = 5;
        break;
    case 7:
        phych = 6;
        break;
    case 8:
        phych = 7;
        break;
#endif
    default:
        P_LOG_ERROR("no suppurt ch: %d\r\n", localch);
        break;
    }
    return phych;
}

int adc_localch_to_phych(uint32_t localch)
{
    int phych;
    switch (localch)
    {
    case 1:
        phych = 0;
        break;
    case 2:
        phych = 1;
        break;
    case 3:
        phych = 2;
        break;
    case 4:
        phych = 3;
        break;
    default:
        P_LOG_ERROR("no suppurt ch: %d\r\n", localch);
        break;
    }
    return phych;
}

void qcs520_write_rf_reg(uint32_t baseAddr, uint32_t *regVal)
{
    if (regVal == NULL)
    {
        P_LOG_ERROR("regVal is NULL");
        return;
    }
    rf_reg_data_set(baseAddr + C_DATA_0_OFFSET_ADDR, regVal[0]);
    rf_reg_data_set(baseAddr + C_DATA_1_OFFSET_ADDR, regVal[1]);
    rf_reg_data_set(baseAddr + C_DATA_2_OFFSET_ADDR, regVal[2]);

    rf_reg_data_set(baseAddr + C_DATA_LATCH_OFFSET_ADDR, 0);
    rf_reg_data_set(baseAddr + C_DATA_LATCH_OFFSET_ADDR, 1);
    rf_reg_data_set(baseAddr + C_DATA_LATCH_OFFSET_ADDR, 0);
}

void qcs520_power_on(uint32_t baseAddr)
{
    uint32_t regVal[3] = {0};
    rf_pwr_ctrl_reg_val_gen(1, regVal);
    qcs520_write_rf_reg(baseAddr, regVal);
}

void qcs520_clk_init(uint32_t baseAddr, uint32_t clkSel, double clkIn)
{
    uint32_t regVal[3] = {0};
    rf_clk_ctrl_reg_val_gen(clkSel, clkIn, regVal);
    qcs520_write_rf_reg(baseAddr, regVal);
}

void qa_dac_start_stop_play(uint32_t logical_ch, uint32_t en)
{
    uint8_t chip_id, local_ch;
    get_qa_out_route(logical_ch, &chip_id, &local_ch);
    P_LOG_DEBUG("Analize physcial ch: %d, to chip: %d, local ch:%d", logical_ch, chip_id, local_ch);
    int phych;
    P_LOG_DEBUG("QA: Set chip: %d dac ch: %d enable status: %d", chip_id, local_ch, en);

    phych = dac_localch_to_phych(local_ch);

    en = (en == 1) ? 1 : 0;
    if (en)
    {
        set_qa_ch_led_status(logical_ch, LED_GREEN);
    }
    else
    {
        set_qa_ch_led_status(logical_ch, LED_OFF);
    }
    if (DEVICE_TYPE == DEV_QCS520_LNRFAWG1020)
    {
        uint32_t regValCh[3] = {0};
        // 此处只做关通道操作, 不做开通道操作, 开通道操作在qa_dac_dds_config或根据AWG波形参数设置执行
        if (en == 0)
        {
            switch (logical_ch)
            {
            case 1:
                rf_link_output_close_reg_val_gen(0, regValCh);
                qcs520_write_rf_reg(C_RF_CARD_0_BASEADDR, regValCh);
                break;
            case 5:
                rf_link_output_close_reg_val_gen(1, regValCh);
                qcs520_write_rf_reg(C_RF_CARD_0_BASEADDR, regValCh);
                break;
            case 2:
                rf_link_output_close_reg_val_gen(0, regValCh);
                qcs520_write_rf_reg(C_RF_CARD_1_BASEADDR, regValCh);
                break;
            case 6:
                rf_link_output_close_reg_val_gen(1, regValCh);
                qcs520_write_rf_reg(C_RF_CARD_1_BASEADDR, regValCh);
                break;
            default:
                P_LOG_ERROR("no suppurt ch: %d\r\n", logical_ch);
                break;
            }
        }
    }
    xdma_write_user_space(chip_id, s_QAUserRegs.m_DAC_config_reg[phych].m_dac_start_play, en);
}

void qa_dac_dds_config(uint32_t logical_ch, uint32_t index, DACDDSConfig_t config)
{
    uint8_t chip_id, local_ch;
    get_qa_out_route(logical_ch, &chip_id, &local_ch);
    P_LOG_DEBUG("Analize physcial ch: %d, to chip: %d, local ch:%d", logical_ch, chip_id, local_ch);

    uint32_t freq_word, phase_word, amp_word, phych;
    P_LOG_DEBUG("QA: Set chip: %d dac ch: %d dds config.", chip_id, local_ch);

    qa_dac_start_stop_play(logical_ch, 0); // 停止输出
    PcieBoardInfo *board_info;
    board_info = get_pcie_board_info();
    P_LOG_DEBUG("Slave card %d QA DAC sample rate %ld", chip_id, board_info->qa_board_dac_sample_freq[chip_id]);
    freq_word = (uint32_t)(config.m_DAC_freq / board_info->qa_board_dac_sample_freq[chip_id] * pow(2, 25));
    phase_word = (uint32_t)(config.m_DAC_Phase / 360 * pow(2, 25));
    amp_word = (uint32_t)(config.m_DAC_AMP * pow(2, 32));
    P_LOG_DEBUG("freq: %lf value: %d(%#x) write to dds index: %d", config.m_DAC_freq, freq_word, freq_word, index);
    P_LOG_DEBUG("phase: %lf value: %d(%#x) write to dds index: %d", config.m_DAC_Phase, phase_word, phase_word, index);
    P_LOG_DEBUG("amp: %lf value: %d(%#x) write to dds index: %d", config.m_DAC_AMP, amp_word, amp_word, index);

    phych = dac_localch_to_phych(local_ch);

    xdma_write_user_space(chip_id, s_QAUserRegs.m_DAC_config_reg[phych].m_dac_freq[index], freq_word);
    xdma_write_user_space(chip_id, s_QAUserRegs.m_DAC_config_reg[phych].m_dac_phase[index], phase_word);
    xdma_write_user_space(chip_id, s_QAUserRegs.m_DAC_config_reg[phych].m_dac_amp[index], amp_word);
    xdma_write_user_space(chip_id, s_QAUserRegs.m_DAC_config_reg[phych].m_dac_en[index], 0);
    xdma_write_user_space(chip_id, s_QAUserRegs.m_DAC_config_reg[phych].m_dac_en[index], 1);
    xdma_write_user_space(chip_id, s_QAUserRegs.m_DAC_config_reg[phych].m_dac_en[index], 0);
}

void qa_qcs520_dac_config_rf(uint32_t logical_ch, DACDDSConfig_t cfg, uint64_t *dac_freq_output)
{
    // QCS520芯片需要配置RF寄存器, 以便将DDS输出频率转换为射频输出频率
    // 此处的通道应传入射频模块的单卡逻辑通道, 需进行转换
    uint32_t regVal[3] = {0};
    switch (logical_ch)
    {
    case 1:
        rf_link_ctrl_reg_val_gen(0, cfg.m_DAC_freq, cfg.m_DAC_ATTEN, regVal, dac_freq_output);
        qcs520_write_rf_reg(C_RF_CARD_0_BASEADDR, regVal);
        break;
    case 5:
        rf_link_ctrl_reg_val_gen(1, cfg.m_DAC_freq, cfg.m_DAC_ATTEN, regVal, dac_freq_output);
        qcs520_write_rf_reg(C_RF_CARD_0_BASEADDR, regVal);
        break;
    case 2:
        rf_link_ctrl_reg_val_gen(0, cfg.m_DAC_freq, cfg.m_DAC_ATTEN, regVal, dac_freq_output);
        qcs520_write_rf_reg(C_RF_CARD_1_BASEADDR, regVal);
        break;
    case 6:
        rf_link_ctrl_reg_val_gen(1, cfg.m_DAC_freq, cfg.m_DAC_ATTEN, regVal, dac_freq_output);
        qcs520_write_rf_reg(C_RF_CARD_1_BASEADDR, regVal);
        break;
    default:
        P_LOG_ERROR("no suppurt ch: %d\r\n", logical_ch);
        break;
    }
}

void qa_dac_dds_config_with_rf(uint32_t logical_ch, uint32_t index, DACDDSConfig_t cfg)
{
    uint8_t chip_id, local_ch;
    get_qa_out_route(logical_ch, &chip_id, &local_ch);
    P_LOG_DEBUG("==========================================");
    P_LOG_DEBUG("Analize physcial ch: %d, to chip: %d, local ch:%d", logical_ch, chip_id, local_ch);

    uint32_t freq_word, phase_word, amp_word, phych;
    P_LOG_DEBUG("QA: Set chip: %d dac ch: %d dds config.", chip_id, local_ch);

    qa_dac_start_stop_play(logical_ch, 0); // 停止输出
    PcieBoardInfo *board_info;
    board_info = get_pcie_board_info();
    P_LOG_DEBUG("Slave card %ld QA DAC sample rate %ld", chip_id, board_info->qa_board_dac_sample_freq[chip_id]);
    uint64_t dac_freq_output = 0;
    qa_qcs520_dac_config_rf(logical_ch, cfg, &dac_freq_output);
    double freqTemp = (double)dac_freq_output * pow(2, 25);
    freq_word = (uint32_t)(freqTemp / board_info->qa_board_dac_sample_freq[chip_id]);
    phase_word = (uint32_t)(cfg.m_DAC_Phase / 360 * pow(2, 25));
    amp_word = (uint32_t)(cfg.m_DAC_AMP * pow(2, 32));

    P_LOG_DEBUG("freq: %ld value: %d(%#x) write to dds index: %d", dac_freq_output, freq_word, freq_word, index);
    P_LOG_DEBUG("phase: %lf value: %d(%#x) write to dds index: %d", cfg.m_DAC_Phase, phase_word, phase_word, index);
    P_LOG_DEBUG("amp: %lf value: %d(%#x) write to dds index: %d", cfg.m_DAC_AMP, amp_word, amp_word, index);
    phych = dac_localch_to_phych(local_ch);
    P_LOG_DEBUG("==========================================");
    xdma_write_user_space(chip_id, s_QAUserRegs.m_DAC_config_reg[phych].m_dac_freq[index], freq_word);
    xdma_write_user_space(chip_id, s_QAUserRegs.m_DAC_config_reg[phych].m_dac_phase[index], phase_word);
    xdma_write_user_space(chip_id, s_QAUserRegs.m_DAC_config_reg[phych].m_dac_amp[index], amp_word);
    xdma_write_user_space(chip_id, s_QAUserRegs.m_DAC_config_reg[phych].m_dac_en[index], 0);
    xdma_write_user_space(chip_id, s_QAUserRegs.m_DAC_config_reg[phych].m_dac_en[index], 1);
    xdma_write_user_space(chip_id, s_QAUserRegs.m_DAC_config_reg[phych].m_dac_en[index], 0);
}

void qa_dac_play_param(uint32_t logical_ch, DACDDSPlayParam_t param)
{
    uint8_t chip_id, local_ch;
    get_qa_out_route(logical_ch, &chip_id, &local_ch);
    P_LOG_DEBUG("Analize physcial ch: %d, to chip: %d, local ch:%d", logical_ch, chip_id, local_ch);

    uint32_t phych;

    P_LOG_DEBUG("QA: Set chip: %d local ch: %d dds play param.", chip_id, local_ch);
    P_LOG_DEBUG("data_len: %d.", param.m_data_len);
    P_LOG_DEBUG("play_times: %d.", param.m_play_times);
    P_LOG_DEBUG("play_delay: %d.", param.m_play_delay);
    P_LOG_DEBUG("play_mode: %d.", param.m_play_mode);
    phych = dac_localch_to_phych(local_ch);
    if (param.m_play_mode == E_DAC_AWG_TRIG_PLAY || param.m_play_mode == E_DAC_AWG_CONT_PLAY)
    {
        param.m_data_len = param.m_data_len / 32;
        P_LOG_DEBUG("play_mode: %s, write data len: %d.", "AWG", param.m_data_len);
    }
    else if (param.m_play_mode == E_DAC_DDS_TRIG_PLAY || param.m_play_mode == E_DAC_DDS_CONT_PLAY)
    {
        param.m_data_len = param.m_data_len / 16;
        P_LOG_DEBUG("play_mode: %s, write data len: %d.", "DDS", param.m_data_len);
    }
    xdma_write_user_space(chip_id, s_QAUserRegs.m_DAC_config_reg[phych].m_dac_data_len, param.m_data_len);
    xdma_write_user_space(chip_id, s_QAUserRegs.m_DAC_config_reg[phych].m_dac_play_times, param.m_play_times);
    xdma_write_user_space(chip_id, s_QAUserRegs.m_DAC_config_reg[phych].m_dac_play_delay, param.m_play_delay);
    xdma_write_user_space(chip_id, s_QAUserRegs.m_DAC_config_reg[phych].m_dac_wait_calc_delay, 0x1);
    xdma_write_user_space(chip_id, s_QAUserRegs.m_DAC_config_reg[phych].m_dac_play_mode, param.m_play_mode);
}

void qa_sample_start_stop(uint32_t logical_ch, uint32_t en)
{
    uint8_t chip_id, local_ch;
    get_qa_in_route(logical_ch, &chip_id, &local_ch);
    P_LOG_DEBUG("Analize physcial ch: %d, to chip: %d, local ch:%d", logical_ch, chip_id, local_ch);

    int phych;
    P_LOG_DEBUG("QA: Set chip: %d sample ch: %d enable status: %d", chip_id, local_ch, en);

    phych = adc_localch_to_phych(local_ch);

    en = (en == 1) ? 1 : 0;

    xdma_write_user_space(chip_id, s_QAUserRegs.m_sample_config_reg[phych].m_sample_start, en);
}

void qa_sample_config(uint32_t logical_ch, SampleConfigReg_t config)
{
    PcieBoardInfo *board_info = get_pcie_board_info();
    uint8_t chip_id, local_ch;
    get_qa_in_route(logical_ch, &chip_id, &local_ch);
    P_LOG_DEBUG("Analize physcial ch: %d, to chip: %d, local ch:%d", logical_ch, chip_id, local_ch);

    int phych;

    P_LOG_DEBUG("QA: Set chip: %d dac ch: %d sample config.", chip_id, local_ch);
    P_LOG_DEBUG("sample_length: %d.", config.m_sample_length);
    P_LOG_DEBUG("sample_delay: %d.", config.m_sample_delay);
    P_LOG_DEBUG("sample_num: %d.", config.m_sample_num);

    phych = adc_localch_to_phych(local_ch);
    if (board_info->qa_sub_type[chip_id] == 4) // 4G板卡采样长度
    {
        config.m_sample_length = config.m_sample_length / 8;
    }
    else if (board_info->qa_sub_type[chip_id] == 8) // 8G板卡采样长度
    {
        config.m_sample_length = config.m_sample_length / 16;
    }
    xdma_write_user_space(chip_id, s_QAUserRegs.m_sample_config_reg[phych].m_sample_mode, 1);
    xdma_write_user_space(chip_id, s_QAUserRegs.m_sample_config_reg[phych].m_sample_length, config.m_sample_length);
    xdma_write_user_space(chip_id, s_QAUserRegs.m_sample_config_reg[phych].m_sample_delay, config.m_sample_delay);
    xdma_write_user_space(chip_id, s_QAUserRegs.m_sample_config_reg[phych].m_sample_num, config.m_sample_num);
}

void qa_adc_start_stop_play(uint32_t logical_ch, uint32_t en)
{
    uint8_t chip_id, local_ch;
    get_qa_in_route(logical_ch, &chip_id, &local_ch);
    P_LOG_DEBUG("Analize physcial ch: %d, to chip: %d, local ch:%d", logical_ch, chip_id, local_ch);

    int phych;

    P_LOG_DEBUG("QA: Set chip: %d adc ch: %d enable status: %d", chip_id, local_ch, en);
    phych = adc_localch_to_phych(local_ch);

    en = (en == 1) ? 1 : 0;

    xdma_write_user_space(chip_id, s_QAUserRegs.m_ADC_config_reg[phych].m_adc_start_play, en);
    if (en)
    {
        start_gain_trig();
    }
}

void qa_adc_config(uint32_t logical_ch, uint32_t index, ADCConfig_t config)
{
    uint8_t chip_id, local_ch;
    get_qa_in_route(logical_ch, &chip_id, &local_ch);
    P_LOG_DEBUG("Analize physcial ch: %d, to chip: %d, local ch:%d", logical_ch, chip_id, local_ch);

    int phych;

    P_LOG_DEBUG("QA: Set chip: %d adc ch: %d adc config.", chip_id, local_ch);
    uint32_t freq_word, phase_word;
    qa_adc_start_stop_play(logical_ch, 0);
    PcieBoardInfo *board_info;
    board_info = get_pcie_board_info();
    P_LOG_DEBUG("Slave card %d QA ADC sample rate %d", chip_id, board_info->qa_board_adc_sample_freq[chip_id]);
    freq_word = (uint32_t)(config.m_adc_freq / board_info->qa_board_adc_sample_freq[chip_id] * pow(2, 25));
    phase_word = (uint32_t)(config.m_adc_phase / 180 * pow(2, 25));

    P_LOG_DEBUG("freq: %.f value: %d(%#x) write to adc index: %d", config.m_adc_freq, freq_word, freq_word, index);
    P_LOG_DEBUG("phase: %.f value: %d(%#x) write to adc index: %d", config.m_adc_phase, phase_word, phase_word, index);

    phych = adc_localch_to_phych(local_ch);

    xdma_write_user_space(chip_id, s_QAUserRegs.m_ADC_config_reg[phych].m_adc_freq[index], freq_word);
    xdma_write_user_space(chip_id, s_QAUserRegs.m_ADC_config_reg[phych].m_adc_phase[index], phase_word);
    xdma_write_user_space(chip_id, s_QAUserRegs.m_ADC_config_reg[phych].m_adc_en[index], 0);
    xdma_write_user_space(chip_id, s_QAUserRegs.m_ADC_config_reg[phych].m_adc_en[index], 1);
    xdma_write_user_space(chip_id, s_QAUserRegs.m_ADC_config_reg[phych].m_adc_en[index], 0);
}

void qa_adc_play_param(uint32_t logical_ch, ADCPlayParam_t param)
{
    uint8_t chip_id, local_ch;
    get_qa_in_route(logical_ch, &chip_id, &local_ch);
    P_LOG_DEBUG("Analize physcial ch: %d, to chip: %d, local ch:%d", logical_ch, chip_id, local_ch);

    int phych;
    P_LOG_DEBUG("QA: Set chip: %d adc ch: %d adc play param.", chip_id, local_ch);
    P_LOG_DEBUG("adc_data_len: %d.", param.m_adc_data_len);
    P_LOG_DEBUG("adc_play_times: %d.", param.m_adc_play_times);
    P_LOG_DEBUG("adc_play_delay: %d.", param.m_adc_play_delay);
    P_LOG_DEBUG("adc_play_mode: %d.", param.m_adc_play_mode);

    phych = adc_localch_to_phych(local_ch);
    param.m_adc_data_len = (uint32_t)(param.m_adc_data_len / 8);
    xdma_write_user_space(chip_id, s_QAUserRegs.m_ADC_config_reg[phych].m_adc_data_len, param.m_adc_data_len);
    xdma_write_user_space(chip_id, s_QAUserRegs.m_ADC_config_reg[phych].m_adc_play_times, param.m_adc_play_times);
    xdma_write_user_space(chip_id, s_QAUserRegs.m_ADC_config_reg[phych].m_adc_play_delay, param.m_adc_play_delay);
    xdma_write_user_space(chip_id, s_QAUserRegs.m_ADC_config_reg[phych].m_adc_play_mode, param.m_adc_play_mode);
}

int qa_get_sample_data(uint32_t logical_ch, uint64_t getLength, uint8_t *buffer)
{
    uint8_t chip_id, local_ch;
    get_qa_in_route(logical_ch, &chip_id, &local_ch);
    P_LOG_DEBUG("Analize physcial ch: %d, to chip: %d, local ch:%d", logical_ch, chip_id, local_ch);

    if (buffer == NULL)
    {
        return -2;
    }
    int rtn = -1, count = 10000;
    uint32_t readVal = 0;
    do
    {
        rtn = xdma_read_user_space(chip_id, s_QAUserRegs.m_adc_mem_status, readVal);
        if ((readVal & 0x03) == 0x3)
        {
            P_LOG_DEBUG("Sampling finished, exit waiting.");
            break;
        }
    } while (count--);
    if (count <= 0 || rtn != 0)
    {
        P_LOG_ERROR("Wait for adc memry status overtime!");
        return -3;
    }
    dma_read_data(chip_id, s_QAUserRegs.m_adc_data_save_base[local_ch], getLength, buffer);
}

int qa_get_sample_state(uint32_t logical_ch)
{
    int ret;
    int count = 10000;
    uint32_t readVal = 0;
    uint8_t chip_id = 0;
    uint8_t local_ch = 0;

    ret = get_qa_in_route(logical_ch, &chip_id, &local_ch);

    if (ret != 0)
    {
        P_LOG_ERROR("get_qa_in_route failed, logical_ch=%u\n", logical_ch);
        return -1;
    }

    P_LOG_DEBUG("logical_ch=%u, chip_id=%u, local_ch=%u\n",
                logical_ch, chip_id, local_ch);

    // while (count-- > 0)
    {
        ret = xdma_read_user_space(chip_id, s_QAUserRegs.m_adc_mem_status, &readVal);
        if (ret != 0)
        {
            P_LOG_ERROR("xdma_read_user_space failed, chip_id=%u\n", chip_id);
            return -1;
        }
        P_LOG_DEBUG("Read No.%d times sample status...%d\n", count, readVal);
        if ((readVal & 0x03) == 0x03)
        {
            P_LOG_DEBUG("Sampling finished\n");
            return 0;
        }

        usleep(100);
    }

    P_LOG_ERROR("Sampling wait timeout, logical_ch=%u, chip_id=%u\n",
                logical_ch, chip_id);
    return -1;
}

int qa_get_demo_state(uint32_t logical_ch)
{
    int ret;
    int count = 10000;
    uint32_t readVal = 0;
    uint8_t chip_id = 0;
    uint8_t local_ch = 0;

    ret = get_qa_in_route(logical_ch, &chip_id, &local_ch);

    if (ret != 0)
    {
        P_LOG_ERROR("get_qa_in_route failed, logical_ch=%u\n", logical_ch);
        return -1;
    }

    P_LOG_DEBUG("logical_ch=%u, chip_id=%u, local_ch=%u\n",
                logical_ch, chip_id, local_ch);

    // while (count-- > 0)
    {
        ret = xdma_read_user_space(chip_id, s_QAUserRegs.m_adc_corr_status, &readVal);
        if (ret != 0)
        {
            P_LOG_ERROR("xdma_read_user_space failed, chip_id=%u\n", chip_id);
            return -1;
        }
        P_LOG_DEBUG("Read No.%d times demod status...%d\n", count, readVal);
        if ((readVal & 0x03) == 0x03)
        {
            P_LOG_DEBUG("demo finished\n");
            return 0;
        }

        usleep(100);
    }

    P_LOG_ERROR("demo wait timeout, logical_ch=%u, chip_id=%u\n", logical_ch, chip_id);

    return -1;
}

int qa_get_ddr_data(uint32_t logical_ch, uint64_t getLength, uint8_t *buffer)
{
    uint8_t chip_id, local_ch;
    get_qa_in_route(logical_ch, &chip_id, &local_ch);
    P_LOG_DEBUG("Analize physcial ch: %d, to chip: %d, local ch:%d", logical_ch, chip_id, local_ch);

    if (buffer == NULL)
    {
        return -2;
    }
    int rtn = -1, count = 10000;
    uint32_t readVal = 0;
    do
    {
        rtn = xdma_read_user_space(chip_id, s_QAUserRegs.m_adc_corr_status, readVal);
        if ((readVal & 0x03) == 0x3)
        {
            P_LOG_DEBUG("DDR data analize finished, exit waiting.");
            break;
        }
    } while (count--);
    if (count <= 0 || rtn != 0)
    {
        P_LOG_ERROR("Wait for adc corr status overtime!");
        return -3;
    }
    dma_read_data(chip_id, s_QAUserRegs.m_adc_decision_res_base[local_ch], getLength * 16 * 16, buffer);
}

void qa_soft_trig_signal(uint32_t logical_ch)
{
    int ret;
    uint32_t readVal = 0;
    uint8_t chip_id = 0;
    uint8_t local_ch = 0;
    ret = get_qa_in_route(logical_ch, &chip_id, &local_ch);
    P_LOG_DEBUG("QA: Set chip: %d trigger once.", chip_id);
    xdma_write_user_space(chip_id, s_QAUserRegs.m_soft_trig, 0);
    xdma_write_user_space(chip_id, s_QAUserRegs.m_soft_trig, 1);
    xdma_write_user_space(chip_id, s_QAUserRegs.m_soft_trig, 0);
}

void start_gain_trig()
{
    common_reg_data_set(SOFT_TRIGGER_BASEADDR + (5 * 4), 0);
    usleep(100);
    common_reg_data_set(SOFT_TRIGGER_BASEADDR + (5 * 4), 1);
    usleep(100);
    common_reg_data_set(SOFT_TRIGGER_BASEADDR + (5 * 4), 0);
}

void qa_trig_source_init(void)
{
    PcieBoardInfo *pBoardInfo = NULL;
    pBoardInfo = get_pcie_board_info();
    if (pBoardInfo == NULL)
    {
        P_LOG_ERROR("get pcie board info error\r\n");
        return;
    }
    // qa subscard default out trigger
    for (uint8_t i = 0; i < pBoardInfo->qa_out_ch_num; i++)
    {
        qa_trigger_source_ctrl(i, 0x1); // 0x01:外部触发源
        // TODO: FPGA修复AXI4跨时钟域访问BUG后可删除该延时
        usleep(10);
    }
}

uint8_t reverse8bit(uint8_t data)
{
    uint8_t res = 0;
    for (int i = 0; i < 8; i++)
    {
        res <<= 1;         // 结果左移腾出最低位
        res |= (data & 1); // 取出data最低位放到res
        data >>= 1;        // 原数据右移，处理下一位
    }
    return res;
}

void qa_set_rf_da_atten(uint32_t logical_ch, float attenVal)
{
    uint8_t chip_id, local_ch;
#if (DEVICE_QA_OUT_CH_NUM == BOARD_QA_OUT_8CH_CHANNEL_NUM)
    logical_ch = logical_ch;
#elif (DEVICE_TYPE == DEV_AWG1000_LNQA1010)
    logical_ch = 5 - logical_ch;
#endif
    get_qa_out_route(logical_ch, &chip_id, &local_ch);
    P_LOG_DEBUG("Analize physcial ch: %d, to chip: %d, local ch:%d", logical_ch, chip_id, local_ch);
    int phych;
    phych = dac_localch_to_phych(local_ch);

    uint8_t setAttenVal = (uint8_t)(attenVal / C_ATTEN_STEP);
    P_LOG_DEBUG("Set atten total value:%d", setAttenVal);
    uint8_t setStage1AttenVal = C_ATTEN_SET_MIN_VAL;
    uint8_t setStage2AttenVal = 0;
    if ((setAttenVal >= 0) && (setAttenVal <= C_STAGE_ATTEN_SET_MAX_VAL))
    {
#if ((DEVICE_TYPE == DEV_AWG1000_LNQA1010) || \
     (DEVICE_TYPE == DEV_QCS520_LNRFAWG1020))
        setStage1AttenVal = reverse8bit(setAttenVal);
#elif ((DEVICE_TYPE == DEV_LNQA1021))
        setStage1AttenVal = setAttenVal;
#endif
        setStage2AttenVal = 0;
        P_LOG_DEBUG("Set RF channel %d atten stage 1:%#x(origin:%#x)...%f",
                    phych,
                    setStage1AttenVal,
                    setAttenVal,
                    attenVal);
    }
    else
    {
        P_LOG_ERROR("Set RF atten ERROR!...%f, %d", attenVal, setAttenVal);
        return;
    }
#if ((DEVICE_TYPE == DEV_AWG1000_LNQA1010) ||   \
     (DEVICE_TYPE == DEV_QCS520_LNRFAWG1020) || \
     (DEVICE_TYPE == DEV_LNQA1021))
    set_ch_atten(phych, C_SET_ATTEN_0, setStage1AttenVal);
#endif
}

void qa_set_rf_ad_atten(uint32_t logical_ch, float attenVal)
{
    uint8_t chip_id, local_ch;
    logical_ch = 5 - logical_ch;
    get_qa_in_route(logical_ch, &chip_id, &local_ch);
    P_LOG_DEBUG("Analize physcial ch: %d, to chip: %d, local ch:%d", logical_ch, chip_id, local_ch);
    int phych;
    phych = adc_localch_to_phych(local_ch) + 4;
    uint8_t setAttenVal = (uint8_t)(attenVal / C_ATTEN_STEP);
    P_LOG_DEBUG("Set atten total value:%d", setAttenVal);
    uint8_t stage1AttenVal = C_ATTEN_SET_MIN_VAL;
    uint8_t stage2AttenVal = 0;
    uint8_t setStage1AttenVal = reverse8bit(stage1AttenVal);
    uint8_t setStage2AttenVal = reverse8bit(stage2AttenVal);
    if ((setAttenVal >= 0) && (setAttenVal <= C_STAGE_ATTEN_SET_MAX_VAL))
    {
        stage1AttenVal = setAttenVal;
        stage2AttenVal = 0;
#if ((DEVICE_TYPE == DEV_AWG1000_LNQA1010) || \
     (DEVICE_TYPE == DEV_QCS520_LNRFAWG1020))
        setStage1AttenVal = reverse8bit(stage1AttenVal);
        setStage2AttenVal = reverse8bit(stage2AttenVal);
#elif ((DEVICE_TYPE == DEV_LNQA1021))
        setStage1AttenVal = stage1AttenVal;
        setStage2AttenVal = stage2AttenVal;
#endif
        P_LOG_DEBUG("Only use stage 1. Set RF channel %d atten stage 1:%#x(origin:%#x), stage 2:%#x(origin:%#x)...%f",
                    phych,
                    setStage1AttenVal,
                    stage1AttenVal,
                    setStage2AttenVal,
                    stage2AttenVal,
                    attenVal);
    }
    else if ((setAttenVal > C_STAGE_ATTEN_SET_MAX_VAL) && (setAttenVal <= C_ATTEN_SET_MAX_VAL))
    {
        stage1AttenVal = C_STAGE_ATTEN_SET_MAX_VAL;
        stage2AttenVal = setAttenVal - C_STAGE_ATTEN_SET_MAX_VAL;
#if ((DEVICE_TYPE == DEV_AWG1000_LNQA1010) || \
     (DEVICE_TYPE == DEV_QCS520_LNRFAWG1020))
        setStage1AttenVal = reverse8bit(stage1AttenVal);
        setStage2AttenVal = reverse8bit(stage2AttenVal);
#elif ((DEVICE_TYPE == DEV_LNQA1021))
        setStage1AttenVal = stage1AttenVal;
        setStage2AttenVal = stage2AttenVal;
#endif
        P_LOG_DEBUG("Use both stage. Set RF channel %d atten stage 1:%#x(origin:%#x), stage 2:%#x(origin:%#x)...%f",
                    phych,
                    setStage1AttenVal,
                    stage1AttenVal,
                    setStage2AttenVal,
                    stage2AttenVal,
                    attenVal);
    }
    else
    {
        P_LOG_ERROR("Set RF atten ERROR!...%f, %d", attenVal, setAttenVal);
        return;
    }
    set_ch_atten(phych, C_SET_ATTEN_0, setStage1AttenVal);
    usleep(100);
    set_ch_atten(phych, C_SET_ATTEN_1, setStage2AttenVal);
}

#define C_DIGITAL_ATTEN_CH_START_BIT 8
#define C_DIGITAL_ATTEN_CH_BIT_WIDTH 8
#define C_DIGITAL_ATTEN_VALUE_START_BIT 0
#define C_DIGITAL_ATTEN_VALUE_BIT_WIDTH 5
#define C_DIGITAL_ATTEN_LATCH_START_BIT 16
#define C_DIGITAL_ATTEN_LATCH_BIT_WIDTH 1

void qa_set_digital_atten(uint32_t logical_ch, uint8_t attenVal)
{
    uint8_t chip_id, local_ch;
    get_qa_in_route(logical_ch, &chip_id, &local_ch);
    P_LOG_DEBUG("Analize physcial ch: %d, to chip: %d, local ch:%d", logical_ch, chip_id, local_ch);
    int phych;
    phych = adc_localch_to_phych(local_ch) + 1;
    uint32_t regVal = C_FIELD_PACK(phych, C_DIGITAL_ATTEN_CH_START_BIT, C_DIGITAL_ATTEN_CH_BIT_WIDTH) |
                      C_FIELD_PACK(attenVal, C_DIGITAL_ATTEN_VALUE_START_BIT, C_DIGITAL_ATTEN_VALUE_BIT_WIDTH) |
                      C_FIELD_PACK(0, C_DIGITAL_ATTEN_LATCH_START_BIT, C_DIGITAL_ATTEN_LATCH_BIT_WIDTH);
    P_LOG_DEBUG("Write digital atten value: %d to channel %d, reg value%#x, phych:%d", attenVal, phych, phych, regVal);
    xdma_write_user_space(chip_id, s_QAUserRegs.m_digital_atten, regVal);
    regVal = C_FIELD_PACK(phych, C_DIGITAL_ATTEN_CH_START_BIT, C_DIGITAL_ATTEN_CH_BIT_WIDTH) |
             C_FIELD_PACK(attenVal, C_DIGITAL_ATTEN_VALUE_START_BIT, C_DIGITAL_ATTEN_VALUE_BIT_WIDTH) |
             C_FIELD_PACK(1, C_DIGITAL_ATTEN_LATCH_START_BIT, C_DIGITAL_ATTEN_LATCH_BIT_WIDTH);
    P_LOG_DEBUG("Write digital atten value: %d to channel %d, reg value%#x, phych:%d", attenVal, attenVal, phych, phych, regVal);
    xdma_write_user_space(chip_id, s_QAUserRegs.m_digital_atten, regVal);
    regVal = C_FIELD_PACK(phych, C_DIGITAL_ATTEN_CH_START_BIT, C_DIGITAL_ATTEN_CH_BIT_WIDTH) |
             C_FIELD_PACK(attenVal, C_DIGITAL_ATTEN_VALUE_START_BIT, C_DIGITAL_ATTEN_VALUE_BIT_WIDTH) |
             C_FIELD_PACK(0, C_DIGITAL_ATTEN_LATCH_START_BIT, C_DIGITAL_ATTEN_LATCH_BIT_WIDTH);
    P_LOG_DEBUG("Write digital atten value: %d to channel %d, reg value%#x, phych:%d", attenVal, phych, phych, phych, regVal);
    xdma_write_user_space(chip_id, s_QAUserRegs.m_digital_atten, regVal);
    usleep(1);
    regVal = C_FIELD_PACK(phych, C_DIGITAL_ATTEN_CH_START_BIT, C_DIGITAL_ATTEN_CH_BIT_WIDTH) |
             C_FIELD_PACK(attenVal, C_DIGITAL_ATTEN_VALUE_START_BIT, C_DIGITAL_ATTEN_VALUE_BIT_WIDTH) |
             C_FIELD_PACK(0, C_DIGITAL_ATTEN_LATCH_START_BIT, C_DIGITAL_ATTEN_LATCH_BIT_WIDTH);
    P_LOG_DEBUG("Write digital atten value: %d to channel %d, reg value%#x, phych:%d", attenVal, phych, phych, phych, regVal);
    xdma_write_user_space(chip_id, s_QAUserRegs.m_digital_atten, regVal);
    regVal = C_FIELD_PACK(phych, C_DIGITAL_ATTEN_CH_START_BIT, C_DIGITAL_ATTEN_CH_BIT_WIDTH) |
             C_FIELD_PACK(attenVal, C_DIGITAL_ATTEN_VALUE_START_BIT, C_DIGITAL_ATTEN_VALUE_BIT_WIDTH) |
             C_FIELD_PACK(1, C_DIGITAL_ATTEN_LATCH_START_BIT, C_DIGITAL_ATTEN_LATCH_BIT_WIDTH);
    P_LOG_DEBUG("Write digital atten value: %d to channel %d, reg value%#x, phych:%d", attenVal, phych, phych, phych, regVal);
    xdma_write_user_space(chip_id, s_QAUserRegs.m_digital_atten, regVal);
    regVal = C_FIELD_PACK(phych, C_DIGITAL_ATTEN_CH_START_BIT, C_DIGITAL_ATTEN_CH_BIT_WIDTH) |
             C_FIELD_PACK(attenVal, C_DIGITAL_ATTEN_VALUE_START_BIT, C_DIGITAL_ATTEN_VALUE_BIT_WIDTH) |
             C_FIELD_PACK(0, C_DIGITAL_ATTEN_LATCH_START_BIT, C_DIGITAL_ATTEN_LATCH_BIT_WIDTH);
    P_LOG_DEBUG("Write digital atten value: %d to channel %d, reg value%#x, phych:%d", attenVal, phych, phych, phych, regVal);
    xdma_write_user_space(chip_id, s_QAUserRegs.m_digital_atten, regVal);
}
void qa_set_internel_delay(uint32_t logical_ch, uint32_t ad_delay_tick, uint32_t da_delay_tick)
{
#define C_MAX_DAC_DELAY_TICK 70
    uint8_t chip_id, local_ch;
    get_qa_in_route(logical_ch, &chip_id, &local_ch);
    P_LOG_DEBUG("Analize physcial ch: %d, to chip: %d, local ch:%d", logical_ch, chip_id, local_ch);
    int phych;
    phych = adc_localch_to_phych(local_ch) + 4;
    if (da_delay_tick > C_MAX_DAC_DELAY_TICK)
    {
        da_delay_tick = C_MAX_DAC_DELAY_TICK;
    }
    P_LOG_DEBUG("Write chip %d channel %d internel ADC delay tick:%d, DAC delay tick:%d", chip_id, phych, ad_delay_tick, da_delay_tick);
    xdma_write_user_space(chip_id, s_QAUserRegs.m_adc_trig_delay_tick, ad_delay_tick);
    xdma_write_user_space(chip_id, s_QAUserRegs.m_dac_trig_delay_tick, da_delay_tick);
}
