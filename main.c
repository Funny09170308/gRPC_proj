#include <stdio.h>
#include <sys/time.h>

#include "main.h"
#include "public/public.h"
#include "./application/app.h"
#include "./pcie/pcie_func.h"
#include "./pcie/qa/qa_func.h"
#include "./pcie/rf/qcs520_rf_ctrl/qcs520_rf_ctrl.h"
#include "./pcie/qa/qa_output_calibration.h"
#include "./axi_gpio/axi_gpio.h"
#include "./spi_dev/spi2_test.h"
#include "./param_mgr/param_mgr.h"
#include "./spi_dev/lmk04828_drv.h"
#include "./lib/include/platform_log/platform_log.h"

int main(void)
{
    setbuf(stdout, NULL);

    plog_init(
        // P_LOG_LEVEL_DEBUG |
        P_LOG_LEVEL_INITIAL |
        // P_LOG_LEVEL_MONITOR |
        P_LOG_LEVEL_INFO |
        P_LOG_LEVEL_WARNING |
        P_LOG_LEVEL_ERROR |
        P_LOG_LEVEL_FATAL);
    // 子卡同步初始化
    clock_sync();
    // 设备参数初始化
    device_info_init();
    // 子卡空间初始化

#define USE_FSBL_PCIE
#ifndef USE_FSBL_PCIE
    // 04828时钟选择
    gpio_set_value(IO_CONFIG_1, 1);
    gpio_set_value(IO_CONFIG_2, 0);
    gpio_set_value(IO_CONFIG_3, 1);
    lmk04828_reario_init();
    cdce6214_reg_config();
    lmkdb1108_reg_config();
    sleep(2);
    pcie_reset(); // i2c IO扩展芯片初始化
#endif
// 子卡空间初始化
#if SLAVE_USE_PCIE
    pcie_dev_init();
    sleep(2);
    sync_init();
    sleep(1);
    slot_mio_pulse_init();
    sleep(2);
    dac_sync_init();
    AWGConfigRegisterInit();
    QAConfigRegisterInit();
#else
    chip2chip_dev_init();
#endif
    // 后IO板内存空间初始化
    public_dev_init();
    slave_card_init();
    sleep(5);
    rf_pwr_supply();
    slave_card_detect();
    /* Load per-channel QA output calibration tables from the executable CWD. */
    qa_output_calibration_init(QA_OUTPUT_CAL_DEFAULT_DIR);
#if (DEVICE_TYPE == DEV_QCS520_LNRFAWG1020)
    qcs520_power_on(C_RF_CARD_1_BASEADDR);
    qcs520_clk_init(C_RF_CARD_1_BASEADDR, 0, 250e6);
#endif
    task_creat();
    while (1)
    {
        temp_monitor();
        sleep(20);
    }
#if SLAVE_USE_PCIE
    pcie_dev_deinit();
#else
    chip2chip_dev_deinit();
#endif
    return 0;
}
