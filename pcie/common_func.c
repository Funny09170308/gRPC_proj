#include <fcntl.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/mman.h>
#include <assert.h>
#include <dirent.h>
#include <poll.h>
#include <errno.h>
#include <pthread.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netinet/tcp.h>

#include "common_func.h"
#include "../device_info.h"
#include "../i2c/i2c_func.h"
#include "../public/public.h"
#include "../pcie/pcie_func.h"
#include "../application/app.h"
#include "../axi_gpio/axi_gpio.h"
#include "../i2c/io_expand/max7300.h"
#include "../axi_device/axi_dev_drv.h"
#include "../lib/include/platform_log/platform_log.h"

/// @brief 设备信息
static systemConfig_t *s_sysConfig;
/// @brief 从卡地址映射信息
static axiDevice_t s_axiChipAddrCtx[CHIP_NUM] = {};
static axiDevice_t s_publicPeripherlAddrCtx = {};
static axiDevice_t s_rfPeripherlAddrCtx = {};
uint8_t s_QALEDOffset[12] = {
    E_LED_01_CTRL,
    E_LED_02_CTRL,
    E_LED_03_CTRL,
    E_LED_04_CTRL,
    E_LED_05_CTRL,
    E_LED_06_CTRL,
    E_LED_07_CTRL,
    E_LED_08_CTRL,
#if ((DEVICE_TYPE == DEV_AWG3000LN_12))
    E_LED_09_CTRL,
    E_LED_10_CTRL,
    E_LED_11_CTRL,
    E_LED_12_CTRL,
#endif
};

uint8_t s_AWGLEDOffset[12] = {
    E_LED_01_CTRL,
    E_LED_02_CTRL,
    E_LED_03_CTRL,
    E_LED_04_CTRL,
    E_LED_05_CTRL,
    E_LED_06_CTRL,
    E_LED_07_CTRL,
    E_LED_08_CTRL,
#if ((DEVICE_TYPE == DEV_AWG3000LN_12))
    E_LED_09_CTRL,
    E_LED_10_CTRL,
    E_LED_11_CTRL,
    E_LED_12_CTRL,
#endif
};

void public_dev_init(void)
{
    get_device_config(&s_sysConfig);
    axi_device_init(&s_publicPeripherlAddrCtx, "public perh", PUBLIC_PERIPHERAL_BASEAADDR, PUBLIC_PERIPHERAL_LENGTH);
    axi_device_init(&s_rfPeripherlAddrCtx, "rf perh", RF_PERIPHERAL_BASEAADDR, RF_PERIPHERAL_LENGTH);

    // max7300_init_all_output_high(C_AXI_I2C_0_PATH, E_MAX7300_LED_CTRL_ADDR);
}

void public_dev_deinit(void)
{
    axi_device_release(&s_publicPeripherlAddrCtx);
    axi_device_release(&s_rfPeripherlAddrCtx);
}

void chip2chip_dev_init(void)
{
    for (uint8_t index; index < CHIP_NUM; ++index)
    {
        uint64_t channelBaseAddr = CHID_CHIP_BASEADDR + (index * (CHIP_SIZE + 1));
        P_LOG_DEBUG("Chip %d physical base addr: %llx", index, channelBaseAddr);
        char nameBuf[AXI_DEVICE_NAME_MAX_LENTH];
        sprintf(nameBuf, "Slave chip %d", (index + 1));
        axi_device_init(&s_axiChipAddrCtx[index], nameBuf, channelBaseAddr, CHIP_SIZE);
    }
}

void chip2chip_dev_deinit(void)
{
    for (uint8_t index; index < CHIP_NUM; ++index)
    {
        if (s_axiChipAddrCtx[index].m_virt_base != NULL)
        {
            axi_device_release(&s_axiChipAddrCtx[index]);
        }
    }
}

void slave_card_init(void)
{
    lnawg_trig_source_init();
    qa_trig_source_init();
}

int chip_calculate(int64_t addr)
{
#define C_RERIO_CARD 4
    int rtn = -1;
    uint16_t highAddr = (addr >> 32) & 0xff;
    if (highAddr >= 0x10 && highAddr < 0x14)
    {
        rtn = 0;
    }
    else if (highAddr >= 0x14 && highAddr < 0x18)
    {
        rtn = 1;
    }
    else if (highAddr >= 0x18 && highAddr < 0x1C)
    {
        rtn = 2;
    }
    else if (highAddr >= 0x1C && highAddr < 0x20)
    {
        rtn = 3;
    }
    else
    {
        rtn = C_RERIO_CARD;
    }
    P_LOG_DEBUG("Address: %#llx high addr: %#x to chip: %d", addr, highAddr, rtn);
    return rtn;
}

int common_reg_data_set(int64_t baseAddr, uint32_t value)
{
    int32_t chip = chip_calculate(baseAddr);
    int32_t *packageBaseAddr;
    int64_t offset;
    if (chip < 0)
    {
        P_LOG_ERROR("Addr phrase to chip failed!...%llx", baseAddr);
        return -1;
    }
    else if (chip == 4)
    {
        offset = (baseAddr - s_publicPeripherlAddrCtx.m_phys_base) / 4;
        packageBaseAddr = s_publicPeripherlAddrCtx.m_virt_base + offset;
    }
    else
    {
        offset = (baseAddr - s_axiChipAddrCtx[chip].m_phys_base) / 4;
        packageBaseAddr = s_axiChipAddrCtx[chip].m_virt_base + offset;
    }
    P_LOG_DEBUG("Write lnawg signal data %#x(Dec:%d) to DDR addr:%#llx(offset: %llx, virt: %#llx)",
                value,
                value,
                baseAddr,
                offset,
                packageBaseAddr);
    *(_IO uint32_t *)packageBaseAddr = value;
    return 0;
}

int rf_reg_data_set(int64_t baseAddr, uint32_t value)
{
    int32_t chip = chip_calculate(baseAddr);
    int32_t *packageBaseAddr;
    int64_t offset;
    if (chip < 0)
    {
        P_LOG_ERROR("Addr phrase to chip failed!...%llx", baseAddr);
        return -1;
    }
    else if (chip == 4)
    {
        offset = (baseAddr - s_rfPeripherlAddrCtx.m_phys_base) / 4;
        packageBaseAddr = s_rfPeripherlAddrCtx.m_virt_base + offset;
    }
    else
    {
        offset = (baseAddr - s_axiChipAddrCtx[chip].m_phys_base) / 4;
        packageBaseAddr = s_axiChipAddrCtx[chip].m_virt_base + offset;
    }
    P_LOG_DEBUG("Write lnawg signal data %#x(Dec:%d) to DDR addr:%#llx(offset: %llx from phy addr:%#llx, virt: %#llx)",
                value,
                value,
                baseAddr,
                offset,
                s_rfPeripherlAddrCtx.m_phys_base,
                packageBaseAddr);
    *(_IO uint32_t *)packageBaseAddr = value;
    return 0;
}

uint32_t common_pcie_user_reg_data_get(int32_t chip, uint64_t baseAddr)
{
    uint32_t rtn = 0;
    xdma_read_user_space(chip, baseAddr, &rtn);
    return rtn;
}

int common_pcie_user_reg_data_set(int32_t chip, uint64_t baseAddr, int32_t value)
{
    return xdma_write_user_space(chip, baseAddr, (uint32_t)value);
}

uint32_t common_reg_data_get(int64_t baseAddr)
{
    uint32_t rtn = 0;
    int32_t chip = chip_calculate(baseAddr);
    uint32_t *packageBaseAddr;
    int64_t offset;
    if (chip < 0)
    {
        P_LOG_ERROR("Addr phrase to chip failed!");
        return -1;
    }
    else if (chip == 4)
    {
        offset = (baseAddr - s_publicPeripherlAddrCtx.m_phys_base) / 4;
        packageBaseAddr = s_publicPeripherlAddrCtx.m_virt_base + offset;
    }
    else
    {
        // 计算偏移量(4字节偏移)
        offset = (baseAddr - s_axiChipAddrCtx[chip].m_phys_base) / 4;
        packageBaseAddr = s_axiChipAddrCtx[chip].m_virt_base + offset;
    }
    P_LOG_DEBUG("Read lnawg signal reg data: %#x(Dec: %d) from addr:%#llx(offset: %llx from phy addr:%#llx, virt: %#llx)",
                rtn,
                rtn,
                baseAddr,
                offset,
                packageBaseAddr);
    rtn = *(_IO uint32_t *)packageBaseAddr;
    return rtn;
}

uint32_t rf_reg_data_get(int64_t baseAddr)
{
    uint32_t rtn = 0;
    int32_t chip = chip_calculate(baseAddr);
    uint32_t *packageBaseAddr;
    int64_t offset;
    if (chip < 0)
    {
        P_LOG_ERROR("Addr phrase to chip failed!");
        return -1;
    }
    else if (chip == 4)
    {
        offset = (baseAddr - s_rfPeripherlAddrCtx.m_phys_base) / 4;
        packageBaseAddr = s_rfPeripherlAddrCtx.m_virt_base + offset;
    }
    else
    {
        // 计算偏移量(4字节偏移)
        offset = (baseAddr - s_axiChipAddrCtx[chip].m_phys_base) / 4;
        packageBaseAddr = s_axiChipAddrCtx[chip].m_virt_base + offset;
    }
    P_LOG_DEBUG("Read lnawg signal reg data: %#x(Dec: %d) from addr:%#llx(offset: %llx, virt: %#llx)",
                rtn,
                rtn,
                baseAddr,
                offset,
                s_rfPeripherlAddrCtx.m_phys_base,
                packageBaseAddr);
    rtn = *(_IO uint32_t *)packageBaseAddr;
    return rtn;
}

int common_huge_data_set(int64_t addr,
                         int totalPackageNum,
                         int sequenceNum,
                         int packageIndex,
                         int *sequenceBuffer)
{
    int32_t chip = chip_calculate(addr);
    if (chip < 0 || chip == 4)
    {
        P_LOG_ERROR("Addr parse to chip failed!");
        return -1;
    }
    int64_t byte_offset = addr - s_axiChipAddrCtx[chip].m_phys_base;
    int64_t word_offset = byte_offset / 4;
    int64_t pkg_start_word = word_offset;
    int32_t *packageBaseAddr = s_axiChipAddrCtx[chip].m_virt_base + pkg_start_word;
    uint64_t phy_addr = s_axiChipAddrCtx[chip].m_phys_base + (pkg_start_word * 4);
    P_LOG_DEBUG("Write package %d/%d to DDR: virt=%p, phy=0x%llx, words=%d",
                packageIndex, totalPackageNum,
                packageBaseAddr,
                phy_addr,
                sequenceNum);
    memcpy(packageBaseAddr, sequenceBuffer, sequenceNum * sizeof(int32_t));

    return 0;
}

int common_huge_data_get(int64_t addr,
                         int32_t length,
                         int32_t *buffer)
{
    int32_t chip = chip_calculate(addr);
    if (chip < 0)
    {
        P_LOG_ERROR("Addr parse to chip failed!");
        return -1;
    }
    // 字节偏移
    int64_t byte_offset = addr - s_axiChipAddrCtx[chip].m_phys_base;
    // 32bit 字偏移
    int64_t word_offset = byte_offset / 4;
    // 正确的源地址
    int32_t *src = s_axiChipAddrCtx[chip].m_virt_base + word_offset;
    // 正确的物理地址
    uint64_t real_phy_addr = s_axiChipAddrCtx[chip].m_phys_base + (word_offset * 4);
    P_LOG_DEBUG("Read package from DDR: virt=%p, phy=0x%llx, length=%d words",
                src,
                real_phy_addr,
                length);
    memcpy(buffer, src, length * sizeof(int32_t));
    return 0;
}

void rerioTriggerSourceSet(uint32_t source)
{
    P_LOG_DEBUG("Set rerio trigger source: %d", source);
    if (source == 0)
    {
        common_reg_data_set(C_RERIO_TRIGGER_BASEADDR + E_TRIGGER_CTRL_0, 1);
        common_reg_data_set(C_RERIO_TRIGGER_BASEADDR + E_TRIGGER_CTRL_1, 0);
        common_reg_data_set(C_RERIO_TRIGGER_BASEADDR + E_TRIGGER_CTRL_1, 1);
    }
    else if (source == 1)
    {
        common_reg_data_set(C_RERIO_TRIGGER_BASEADDR + E_TRIGGER_CTRL_0, 1);
        common_reg_data_set(C_RERIO_TRIGGER_BASEADDR + E_TRIGGER_CTRL_1, 1);
        common_reg_data_set(C_RERIO_TRIGGER_BASEADDR + E_TRIGGER_CTRL_1, 1);
    }
}

void LED_control(uint8_t offset, uint32_t status)
{
    max7300_set_led_color(C_AXI_I2C_0_PATH, E_MAX7300_LED_CTRL_ADDR, offset, status);
}

void status_led_ctrl(uint8_t ok)
{
    if (ok)
    {
        DIR *dir = opendir("/dev");
        struct dirent *entry;
        while ((entry = readdir(dir)) != NULL)
        {
            // 检测xdma设备节点
            if (strncmp(entry->d_name, "xdma", 4) == 0)
            {
                closedir(dir);
                LED_control(E_LED_A, LED_GREEN);
                return;
            }
        }
        LED_control(E_LED_A, LED_GREEN & LED_RED);
        closedir(dir);
        return;
    }
    else
    {
        LED_control(E_LED_A, LED_RED);
        return;
    }
}

#define TEMPERATURE_WALL 95.0f
#define RERIO_KERNEL_TEMP_PATH "/sys/bus/iio/devices/iio:device0/in_temp8_raw" // Temp_FPD PS主域
#define RERIO_FPGA_TEMP_PATH "/sys/bus/iio/devices/iio:device0/in_temp20_raw"  // Temp_PL FPGA

// 读取iio raw温度，成功返回温度；失败返回 -999.0f
float read_temperature(void)
{
    FILE *fp;
    int raw;
    int ret;
    int retry = 2; // 失败重试2次

    while (retry-- > 0)
    {
        fp = fopen(RERIO_KERNEL_TEMP_PATH, "r");
        if (fp == NULL)
        {
            perror("open temp file fail");
            usleep(5000);
            continue;
        }

        ret = fscanf(fp, "%d", &raw);
        fclose(fp);

        if (ret == 1)
        {
            return ((raw * 509.314f) / 65536.0f) - 280.23f;
        }
        P_LOG_WARNING("fscanf temp raw failed ret=%d, retry=%d", ret, retry);
        usleep(5000);
    }
    P_LOG_ERROR("read kernel temp all retry failed");
    return -999.0f;
}

void cut_off_slave_power(void)
{
#define slave_pwr_0 GPIO_BASE + EMIO_CHIP_OFFSET + 15
#define slave_pwr_1 GPIO_BASE + EMIO_CHIP_OFFSET + 16
#define slave_pwr_2 GPIO_BASE + EMIO_CHIP_OFFSET + 17
#define slave_pwr_3 GPIO_BASE + EMIO_CHIP_OFFSET + 18
    int gpios[] = {slave_pwr_0, slave_pwr_1, slave_pwr_2, slave_pwr_3};
    int i;

    for (i = 0; i < sizeof(gpios) / sizeof(gpios[0]); i++)
    {
        sys_gpio_export(gpios[i]);
        sys_gpio_set_direction(gpios[i], "out");
        sys_gpio_set_value(gpios[i], 0);
    }
}

PcieBoardInfo *s_boardInfo;

void temp_monitor(void)
{
#if (DEVICE_AWG_CH_NUM == BOARD_AWG_2CH_CHANNEL_NUM)
#define AWG_TEMP_OFFSET (0x00010000 + (100 << 2))
#elif (DEVICE_AWG_CH_NUM == BOARD_AWG_4CH_CHANNEL_NUM)
#define AWG_TEMP_OFFSET (0x00010000 + (7 << 2))
#endif
#define QA_TEMP_OFFSET (0x00010000 + (1 << 2))
    s_boardInfo = get_pcie_board_info();
    float kernel_temp = read_temperature();

    // 读取异常，直接跳过本次判断，不要拿垃圾值做过温保护！
    if (kernel_temp < -100.0f)
    {
        P_LOG_ERROR("Read kernel temperature read error, skip check");
    }
    else
    {
        P_LOG_MONITOR("Kernel temp: %.2f", kernel_temp);
        if (kernel_temp >= TEMPERATURE_WALL)
        {
            cut_off_slave_power();
            status_led_ctrl(0);
            P_LOG_ERROR("Temperature too high! Kernel temp: %.2f", kernel_temp);
        }
    }

    uint32_t value;
    /* AWG 温度巡检 */
    for (uint8_t i = 0; i < s_boardInfo->board_num; ++i)
    {
        if (s_boardInfo->items[i].dev_type == DEV_TYPE_AWG ||
            s_boardInfo->items[i].dev_type == DEV_TYPE_AWG_4CH)
        {
            value = common_pcie_user_reg_data_get(i, AWG_TEMP_OFFSET);
            float slave_temp = value * 507.5921310f / 65536.0f - 279.42657680f;
            P_LOG_MONITOR("AWG%d temp: %.2f", (i + 1), slave_temp);
            if (slave_temp >= TEMPERATURE_WALL)
            {
                cut_off_slave_power();
                status_led_ctrl(0);
                P_LOG_ERROR("Temperature too high! AWG%d temp: %.2f", (i + 1), slave_temp);
                while (1)
                {
                }
            }
        }
    }

    /* QA 温度巡检 */
    for (uint8_t i = 0; i < s_boardInfo->board_num; ++i)
    {
        if (s_boardInfo->items[i].dev_type == DEV_TYPE_QA)
        {
            value = common_pcie_user_reg_data_get(i, QA_TEMP_OFFSET);
            float slave_temp = value * 507.5921310f / 65536.0f - 279.42657680f;
            P_LOG_MONITOR("QA%d temp: %.2f", (i + 1), slave_temp);
            if (slave_temp >= TEMPERATURE_WALL)
            {
                cut_off_slave_power();
                status_led_ctrl(0);
                P_LOG_ERROR("Temperature too high! QA%d temp: %.2f", (i + 1), slave_temp);
                while (1)
                {
                }
            }
        }
    }
}

char *device_ip_addr_get(void)
{
    char ip[20];
    strncpy(ip, s_sysConfig->ip, IP_STR_LEN - 1);
    P_LOG_DEBUG("Get sys ip: %s to file", ip);
    return ip;
}

void device_ip_addr_set(const char *ip)
{
    strncpy(s_sysConfig->ip, ip, IP_STR_LEN - 1);
    s_sysConfig->ip[IP_STR_LEN - 1] = '\0';
    P_LOG_DEBUG("Ready to write ip: %s to file", s_sysConfig->ip);
    if (0 == save_device_config(DEVICE_CONFIG_PATH, s_sysConfig))
    {
        P_LOG_DEBUG("Write ip: %s to file succeed", s_sysConfig->ip);
    }
}

void device_ip_addr_dhcp_set(int dhcpEn)
{
    s_sysConfig->dhcpen = dhcpEn;
    P_LOG_DEBUG("Ready to write dhcpen: %d to file", s_sysConfig->dhcpen);
    if (0 == save_device_config(DEVICE_CONFIG_PATH, s_sysConfig))
    {
        P_LOG_DEBUG("Write dchpen: %d to file succeed", s_sysConfig->dhcpen);
    }
}

void device_mac_addr_set(const char *mac)
{
    strncpy(s_sysConfig->mac, mac, MAC_STR_LEN - 1);
    s_sysConfig->mac[MAC_STR_LEN - 1] = '\0';
    P_LOG_DEBUG("Ready to write mac: %s to file", s_sysConfig->mac);
    if (0 == save_device_config(DEVICE_CONFIG_PATH, s_sysConfig))
    {
        P_LOG_DEBUG("Write mac: %s to file succeed", s_sysConfig->mac);
    }
}

void set_qa_ch_led_status(int32_t logical_ch, int32_t status)
{
    P_LOG_DEBUG("Set channel %d led status: %d", logical_ch, status);
    LED_control(s_QALEDOffset[logical_ch - 1], status);
}

void set_awg_ch_led_status(int32_t logical_ch, int32_t status)
{
    P_LOG_DEBUG("Set channel %d led status: %d", logical_ch, status);
    LED_control(s_AWGLEDOffset[logical_ch - 1], status);
}

void set_reaio_feadback_test(uint32_t en, uint32_t fb_trig_delay, uint32_t seq_sel)
{
    P_LOG_DEBUG("Set rear io feadback test en:%d, delay: %d seqsel: %d", en, fb_trig_delay, seq_sel);
    common_reg_data_set(SOFT_TRIGGER_BASEADDR + (0x100 * 4), en);
    common_reg_data_set(SOFT_TRIGGER_BASEADDR + (0x103 * 4), fb_trig_delay);
    common_reg_data_set(SOFT_TRIGGER_BASEADDR + (0x104 * 4), seq_sel);
}

void get_reaio_feadback_test(uint32_t *en, uint32_t *fb_trig_delay, uint32_t *seq_sel)
{
    P_LOG_DEBUG("Get rear io feadback test param");
    *en = common_reg_data_get(SOFT_TRIGGER_BASEADDR + (0x100 * 4));
    *fb_trig_delay = common_reg_data_get(SOFT_TRIGGER_BASEADDR + (0x103 * 4));
    *seq_sel = common_reg_data_get(SOFT_TRIGGER_BASEADDR + (0x104 * 4));
}
