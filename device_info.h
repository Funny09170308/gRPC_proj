/********************************************
 * File : device_info.h
 * Version : V0.1.0
 * Author : ZWDX
 * Date : 2026.03.10
 ********************************************/
#ifndef __DEVICE_INFO_H__
#define __DEVICE_INFO_H__

#define _IO volatile

#include "stdint.h"
#define SOFTWARE_VERSION "Ver0.2.0"
#define VENDER_NAME "ZWDX"

// ===================== 设备支持的子卡类型 ===================== //
// 子卡类型定义, 设备类型+单子卡通道数(只看单子卡通道数, 总通道数由卡件数自动计算)
#define BOARD_AWG_2CH_CHANNEL_NUM 2
#define BOARD_AWG_4CH_CHANNEL_NUM 4

#define BOARD_QA_IN_4CH_CHANNEL_NUM 4
#define BOARD_QA_OUT_4CH_CHANNEL_NUM 4

#define BOARD_QA_IN_0CH_CHANNEL_NUM 0
#define BOARD_QA_OUT_8CH_CHANNEL_NUM 8

#define DEVICE_AWG_DEMODEULATE_4COMPONET_NUM 4
#define DEVICE_AWG_DEMODEULATE_16COMPONET_NUM 16

// 最大支持多因解调
#define BOARD_QA_DEMODEULATE_4COMPONET_NUM 4
#define BOARD_QA_DEMODEULATE_16COMPONET_NUM 16
// ===================== 设备支持的子卡类型 ===================== //

// ===================== 设备类型定义 ===================== //
// 保留旧设备兼容
#define DEV_OLD_LNQA1010 0
#define DEV_OLD_LNQA1010 1

// 设备类型, 与设备型号对其, 用于区分机箱可识别的组合卡件类型
#define DEV_AWG1000_LNQA1010 1   // 2通道AWG&4通道QA
#define DEV_AWG3000LN_12 2       // 4通道AWG
#define DEV_QCS520_LNRFAWG1020 3 // 4通道QA&4通道AWG
#define DEV_LNRFAWG1010 4        // 4通道AWG&8通道QA
#define DEV_LNQA1021 5           // 4通道QA

/*
 * 新增设备先分清设备的AWG卡件类型
 * 添加设备的时候注意替换所有条件分支
 * 1. #if (DEVICE_TYPE = xxx)
 * 2. #if (DEVICE_AWG_CH_NUM = xxx)
 * 3. #if (DEVICE_QA_OUT_CH_NUM = xxx)
 * 4. #if (DEVICE_QA_IN_CH_NUM = xxx)
 */
// 最终设备定义, 设备特性由此区分
// #define DEVICE_TYPE DEV_AWG1000_LNQA1010
// #define DEVICE_TYPE DEV_AWG3000LN_12
#define DEVICE_TYPE DEV_QCS520_LNRFAWG1020
// #define DEVICE_TYPE DEV_LNRFAWG1010
// #define DEVICE_TYPE DEV_LNQA1021

// 设备特性区分, 差异化的全局定义在此处
// 当前编译版本适合哪些子卡
#if (DEVICE_TYPE == DEV_AWG1000_LNQA1010)
// 适配2通道AWG卡件和4通道QA组成的设备
#define CURRENT_DEV_SUPPORT "AWG1010_LNQA1010"
#define DEVICE_AWG_CH_NUM BOARD_AWG_2CH_CHANNEL_NUM
#define DEVICE_QA_IN_CH_NUM BOARD_QA_IN_4CH_CHANNEL_NUM
#define DEVICE_QA_OUT_CH_NUM BOARD_QA_OUT_4CH_CHANNEL_NUM
#define DEVICE_QA_DEMODEULATE_COMPONET_NUM BOARD_QA_DEMODEULATE_16COMPONET_NUM
#define DEVICE_AWG_DEMODEULATE_COMPONET_NUM DEVICE_AWG_DEMODEULATE_4COMPONET_NUM
#elif (DEVICE_TYPE == DEV_AWG3000LN_12)
// 适配4通道AWG卡件和4通道QA组成的设备
#define CURRENT_DEV_SUPPORT "AWG3000LN_12"
#define DEVICE_AWG_CH_NUM BOARD_AWG_4CH_CHANNEL_NUM
#define DEVICE_QA_IN_CH_NUM BOARD_QA_IN_4CH_CHANNEL_NUM
#define DEVICE_QA_OUT_CH_NUM BOARD_QA_OUT_4CH_CHANNEL_NUM
#define DEVICE_QA_DEMODEULATE_COMPONET_NUM BOARD_QA_DEMODEULATE_4COMPONET_NUM
#define DEVICE_AWG_DEMODEULATE_COMPONET_NUM DEVICE_AWG_DEMODEULATE_4COMPONET_NUM
#elif (DEVICE_TYPE == DEV_LNRFAWG1010)
// 适配4通道AWG卡件和8通道QA组成的设备
#define CURRENT_DEV_SUPPORT "LNRFAWG1010"
#define DEVICE_AWG_CH_NUM BOARD_AWG_4CH_CHANNEL_NUM
#define DEVICE_QA_IN_CH_NUM BOARD_QA_IN_0CH_CHANNEL_NUM
#define DEVICE_QA_OUT_CH_NUM BOARD_QA_OUT_8CH_CHANNEL_NUM
#define DEVICE_QA_DEMODEULATE_COMPONET_NUM BOARD_QA_DEMODEULATE_16COMPONET_NUM
#define DEVICE_AWG_DEMODEULATE_COMPONET_NUM DEVICE_AWG_DEMODEULATE_4COMPONET_NUM
#elif (DEVICE_TYPE == DEV_LNQA1021)
// 适配2通道AWG卡件和4通道QA组成的设备
#define CURRENT_DEV_SUPPORT "LNQA1021"
#define DEVICE_AWG_CH_NUM BOARD_AWG_2CH_CHANNEL_NUM
#define DEVICE_QA_IN_CH_NUM BOARD_QA_IN_4CH_CHANNEL_NUM
#define DEVICE_QA_OUT_CH_NUM BOARD_QA_OUT_4CH_CHANNEL_NUM
#define DEVICE_QA_DEMODEULATE_COMPONET_NUM BOARD_QA_DEMODEULATE_16COMPONET_NUM
#define DEVICE_AWG_DEMODEULATE_COMPONET_NUM DEVICE_AWG_DEMODEULATE_4COMPONET_NUM
#elif (DEVICE_TYPE == DEV_QCS520_LNRFAWG1020)
// 适配2通道AWG卡件和4通道QA组成的设备
#define CURRENT_DEV_SUPPORT "QCS520_LNRFAWG1020"
#define DEVICE_AWG_CH_NUM BOARD_AWG_4CH_CHANNEL_NUM
#define DEVICE_QA_IN_CH_NUM BOARD_QA_IN_0CH_CHANNEL_NUM
#define DEVICE_QA_OUT_CH_NUM BOARD_QA_OUT_8CH_CHANNEL_NUM
#define DEVICE_QA_DEMODEULATE_COMPONET_NUM BOARD_QA_DEMODEULATE_4COMPONET_NUM
#define DEVICE_AWG_DEMODEULATE_COMPONET_NUM DEVICE_AWG_DEMODEULATE_4COMPONET_NUM
#else
#endif

#define CURRENT_SOFTWARE_VERSION CURRENT_DEV_SUPPORT "_" SOFTWARE_VERSION
// ===================== 设备类型定义 ===================== //

#define SLAVE_USE_PCIE 1

#if SLAVE_USE_PCIE == 0
#define DEVICE_NAME "SILICON_BASED_c2c"
#else
#define DEVICE_NAME "SILICON_BASED_pcie"
#endif
// ===================== PCIe子卡地址分区定义 ===================== //
#define C_SLAVE_CARD_PCIE_BASEADDR 0x10000
// ===================== PCIe子卡地址分区定义 ===================== //

// ===================== 通用地址地址分区定义 ===================== //
#define PUBLIC_PERIPHERAL_BASEAADDR 0x80040000
#define SOFT_TRIGGER_BASEADDR 0x80050000
#define PUBLIC_PERIPHERAL_LENGTH 0x20000

#define RF_PERIPHERAL_BASEAADDR 0x80010000
#define RF_PERIPHERAL_LENGTH 0x1000
// ===================== Chip2Chip 子卡地址分区定义 ===================== //

// 子卡数量
#define CHIP_NUM 4
// 子卡起始地址
#define CHID_CHIP_BASEADDR 0x1000000000
// 子卡可访问空间
#define CHIP_SIZE 0x3ffffffff

// ===================== Chip2Chip 子卡地址分区定义 ===================== //

// ===================== PCIe 子卡地址分区定义 ===================== //
#define CHIP_USER_SPACE_BASEADDR 0x0
#define CHIP_USER_SPACE_LENGTH 0x400

#define CHIP_USER_SPACE_BASEADDR 0x0
#define CHIP_USER_SPACE_LENGTH 0x400

#endif // __DEVICE_INFO_H__
