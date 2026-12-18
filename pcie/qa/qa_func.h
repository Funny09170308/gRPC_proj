#ifndef __QA_FUNC_H__
#define __QA_FUNC_H__

#include <stdint.h>
#include "../../device_info.h"
#include "../common_func.h"

// ============ XDMA-user space偏移地址 ============//
#define SYSTEM_CONFIG_BASE 0x0000
#define DAC_CONFIG_BASE 0x0400
#define ADC_CONFIG_BASE 0x0800
#define ADC_SAMPLE_BASE 0x0C00

#define STATUS_BASE 0x1000 * 4
#define ADC1_RES_BASE 0x1200 * 4
#define ADC2_RES_BASE 0x1300 * 4

typedef enum
{
    E_DAC_AWG_TRIG_PLAY = 1,
    E_DAC_AWG_CONT_PLAY = 2,
    E_DAC_DDS_TRIG_PLAY = 3,
    E_DAC_DDS_CONT_PLAY = 4,
};

#ifdef __cplusplus
extern "C"
{
#endif

    typedef enum
    {
        E_TRIGGER_SOURCE_CTRL = C_SLAVE_CARD_PCIE_BASEADDR + 1 * 4,
        E_TRIGGER_SOURCE_SEL = C_SLAVE_CARD_PCIE_BASEADDR + 3 * 4,
    } QAUserSpaceReg_t;

    typedef struct
    {
        uint32_t m_dac_en[DEVICE_QA_DEMODEULATE_COMPONET_NUM];
        uint32_t m_dac_freq[DEVICE_QA_DEMODEULATE_COMPONET_NUM];
        uint32_t m_dac_phase[DEVICE_QA_DEMODEULATE_COMPONET_NUM];
        uint32_t m_dac_amp[DEVICE_QA_DEMODEULATE_COMPONET_NUM];
        uint32_t m_dac_data_len;
        uint32_t m_dac_play_times;
        uint32_t m_dac_play_delay;
        uint32_t m_dac_wait_calc_delay;
        uint32_t m_dac_play_mode;
        uint32_t m_dac_start_play;
    } DACConfigReg_t;

    typedef struct
    {
        uint32_t m_adc_en[DEVICE_QA_DEMODEULATE_COMPONET_NUM];
        uint32_t m_adc_freq[DEVICE_QA_DEMODEULATE_COMPONET_NUM];
        uint32_t m_adc_phase[DEVICE_QA_DEMODEULATE_COMPONET_NUM];
        uint32_t m_adc_data_len;
        uint32_t m_adc_play_times;
        uint32_t m_adc_play_delay;
        uint32_t m_adc_play_mode;
        uint32_t m_adc_start_play;
    } ADCConfigReg_t;

    typedef struct
    {
        uint32_t m_de_real[DEVICE_QA_DEMODEULATE_COMPONET_NUM];
        uint32_t m_de_imag[DEVICE_QA_DEMODEULATE_COMPONET_NUM];
        uint32_t m_de_value_l[DEVICE_QA_DEMODEULATE_COMPONET_NUM];
        uint32_t m_de_value_h[DEVICE_QA_DEMODEULATE_COMPONET_NUM];
        uint32_t m_de_result;
    } DEConfigReg_t;

    typedef struct
    {
        uint32_t m_sample_start;
        uint32_t m_sample_mode;
        uint32_t m_sample_length;
        uint32_t m_sample_delay;
        uint32_t m_sample_num;
    } SampleConfigReg_t;

    typedef struct
    {
        uint32_t m_decision_cnt[DEVICE_QA_DEMODEULATE_COMPONET_NUM];
    } decisionCntReg_t;

    typedef struct
    {
        uint32_t m_soft_trig;
        uint32_t m_trigger_mode;
        uint32_t m_trigger_source;
        uint32_t m_adc_trig_delay_tick;
        uint32_t m_dac_trig_delay_tick;
        uint32_t m_digital_atten;
        uint32_t m_temperature;
        DACConfigReg_t m_DAC_config_reg[DEVICE_QA_OUT_CH_NUM];
        ADCConfigReg_t m_ADC_config_reg[DEVICE_QA_OUT_CH_NUM];
        DEConfigReg_t m_DE_config_reg[DEVICE_QA_OUT_CH_NUM];
        SampleConfigReg_t m_sample_config_reg[DEVICE_QA_OUT_CH_NUM];
        decisionCntReg_t m_decision_cnt_reg[DEVICE_QA_OUT_CH_NUM];
        uint32_t m_device_id;
        uint32_t m_adc_mem_status;  // adc采集状态
        uint32_t m_adc_corr_status; // adc解调状态
        uint32_t m_dac_play_status; // dac播放状态
        uint64_t m_dac_ram_base[DEVICE_QA_OUT_CH_NUM];
        uint64_t m_adc_data_save_base[DEVICE_QA_OUT_CH_NUM];
        uint64_t m_adc_decision_res_base[DEVICE_QA_OUT_CH_NUM];
        uint64_t m_adc_ddr_base[DEVICE_QA_OUT_CH_NUM];
    } QAUserReg_t;

    typedef struct
    {
        double m_DAC_freq;
        double m_DAC_Phase;
        double m_DAC_AMP;
        double m_DAC_ATTEN;
    } DACDDSConfig_t;

    typedef struct
    {
        uint32_t m_data_len;
        uint32_t m_play_times;
        uint32_t m_play_delay;
        uint32_t m_wait_calc_delay;
        uint32_t m_play_mode;
    } DACDDSPlayParam_t;
    typedef struct
    {
        float m_adc_freq;
        float m_adc_phase;
    } ADCConfig_t;

    typedef struct
    {
        uint32_t m_adc_data_len;
        uint32_t m_adc_play_times;
        uint32_t m_adc_play_delay;
        uint32_t m_adc_play_mode;
    } ADCPlayParam_t;

    /// @brief 初始化QA卡件寄存器偏移
    void QAConfigRegisterInit(void);

    /// @brief 触发源设置(0:内触发;1:外触发;)
    void qa_trigger_source_ctrl(uint32_t logical_ch, uint32_t source);
    /// @brief dac dds配置
    void qa_dac_dds_config(uint32_t logical_ch, uint32_t index, DACDDSConfig_t config);
    void qa_dac_dds_config_with_rf(uint32_t logical_ch, uint32_t index, DACDDSConfig_t cfg);
    /// @brief dac播放参数
    void qa_dac_play_param(uint32_t logical_ch, DACDDSPlayParam_t param);
    /// @brief dac启停
    void qa_dac_start_stop_play(uint32_t logical_ch, uint32_t en);
    /// @brief 采样参数配置
    void qa_sample_config(uint32_t logical_ch, SampleConfigReg_t config);
    /// @brief 采样启停
    void qa_sample_start_stop(uint32_t logical_ch, uint32_t en);
    /// @brief adc参数配置
    void qa_adc_config(uint32_t logical_ch, uint32_t index, ADCConfig_t config);
    /// @brief adc播放参数
    void qa_adc_play_param(uint32_t logical_ch, ADCPlayParam_t param);
    /// @brief adc启停
    void qa_adc_start_stop_play(uint32_t logical_ch, uint32_t en);
    /// @brief 回读采样数据
    int qa_get_sample_data(uint32_t logical_ch, uint64_t getLength, uint8_t *buffer);
    /// @brief 回读解调数据
    int qa_get_ddr_data(uint32_t logical_ch, uint64_t getLength, uint8_t *buffer);
    /// @brief 软触发
    void qa_soft_trig_signal(uint32_t logical_ch);
    void qa_qcs520_dac_config_rf(uint32_t logical_ch, DACDDSConfig_t cfg, uint64_t *dac_freq_output);
    void qcs520_power_on(uint32_t baseAddr);
    void qcs520_clk_init(uint32_t baseAddr, uint32_t clkSel, double clkIn);

    int qa_get_sample_state(uint32_t logical_ch);
    int qa_get_demo_state(uint32_t logical_ch);

    void start_gain_trig();

    void qa_trig_source_init(void);
    void qa_set_digital_atten(uint32_t logical_ch, uint8_t attenVal);
    void qa_set_rf_da_atten(uint32_t logical_ch, float attenVal);
    void qa_set_rf_ad_atten(uint32_t logical_ch, float attenVal);
    void qa_set_internel_delay(uint32_t logical_ch, uint32_t ad_delay_tick, uint32_t da_delay_tick);
#ifdef __cplusplus
}
#endif
#endif // __QA_FUNC_H__
