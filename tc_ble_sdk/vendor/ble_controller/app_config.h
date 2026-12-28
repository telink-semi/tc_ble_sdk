/********************************************************************************************************
 * @file    app_config.h
 *
 * @brief   This is the header file for BLE SDK
 *
 * @author  BLE GROUP
 * @date    2020.06
 *
 * @par     Copyright (c) 2020, Telink Semiconductor (Shanghai) Co., Ltd. ("TELINK")
 *
 *          Licensed under the Apache License, Version 2.0 (the "License");
 *          you may not use this file except in compliance with the License.
 *          You may obtain a copy of the License at
 *
 *              http://www.apache.org/licenses/LICENSE-2.0
 *
 *          Unless required by applicable law or agreed to in writing, software
 *          distributed under the License is distributed on an "AS IS" BASIS,
 *          WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 *          See the License for the specific language governing permissions and
 *          limitations under the License.
 *
 *******************************************************************************************************/
#pragma once

#include"config.h"

#define ACL_CENTRAL_MAX_NUM 1
#define ACL_PERIPHR_MAX_NUM 1
#define USED_MAX_CONN_NUM   (ACL_CENTRAL_MAX_NUM + ACL_PERIPHR_MAX_NUM)

/* Flash Protection:
 * 1. Flash protection is enabled by default in SDK. User must enable this function on their final mass production application.
 * 2. User should use "Unlock" command in Telink BDT tool for Flash access during development and debugging phase.
 * 3. Flash protection demonstration in SDK is a reference design based on sample code. Considering that user's final application may
 *    different from sample code, for example, user's final firmware size is bigger, or user have a different OTA design, or user need
 *    store more data in some other area of Flash, all these differences imply that Flash protection reference design in SDK can not
 *    be directly used on user's mass production application without any change. User should refer to sample code, understand the
 *    principles and methods, then change and implement a more appropriate mechanism according to their application if needed.
 */
#define APP_FLASH_PROTECTION_ENABLE 1

/* User must check battery voltage on mass production application to prevent abnormal writing or erasing Flash at a low voltage !!! */
#define APP_BATT_CHECK_ENABLE 0

#define HCI_DFU_EN 1
#define HCI_TR_EN  1

///////////////////////// UART Configuration ////////////////////////////////////////////////////
#if ((CHIP_TYPE == CHIP_TYPE_TC321X))
    #define UART_NUM                                UART0
    #define UART_CONVERT(...)                       UART_NUM,__VA_ARGS__
    #define HCI_TR_RX_PIN                           GPIO_PD0
    #define HCI_TR_TX_PIN                           GPIO_PD1
#elif (CHIP_TYPE == CHIP_TYPE_TC123X)
    #define UART_NUM                                UART0
    #define UART_CONVERT(...)                       UART_NUM,__VA_ARGS__
    #define HCI_TR_RX_PIN                           GPIO_PA0
    #define HCI_TR_TX_PIN                           GPIO_PA2
#else
    #define UART_NUM
    #define UART_CONVERT(...)   __VA_ARGS__
    #define HCI_TR_RX_PIN                           UART_RX_PB0
    #define HCI_TR_TX_PIN                           UART_TX_PA2
#endif
#define HCI_TR_BAUDRATE (1000000)

///////////////////////// DEBUG  Configuration ////////////////////////////////////////////////
#define DEBUG_GPIO_ENABLE       0
#define UART_PRINT_DEBUG_ENABLE 0  //printf

#define APP_LOG_EN             1
#define APP_KEY_LOG_EN         1
#define APP_CONTR_EVENT_LOG_EN 1  //controller event log
#define APP_FLASH_INIT_LOG_EN  1
#define APP_FLASH_PROT_LOG_EN  1
#define APP_BATT_CHECK_LOG_EN  1

/////////////////////// Board Select Configuration ///////////////////////////////
#if (CHIP_TYPE == CHIP_TYPE_825x)
    //Only support BOARD_825X_EVK_C1T139A30
    #define BOARD_SELECT                            BOARD_825X_EVK_C1T139A30
#elif (CHIP_TYPE == CHIP_TYPE_827x)
    //Only support BOARD_827X_EVK_C1T197A30
    #define BOARD_SELECT                            BOARD_827X_EVK_C1T197A30
#elif (CHIP_TYPE == CHIP_TYPE_TC321X)
    //Only support BOARD_TC321X_EVK_C1T357A20 & BOARD_TC321X_EVK_C1T357A20_V2_1
    #define BOARD_SELECT                            BOARD_TC321X_EVK_C1T357A20_V2_1
#elif (CHIP_TYPE == CHIP_TYPE_TC123X)
    //Only support BOARD_TC123X_EVK_C1T415A20 & BOARD_TC123X_EVK_C1T414A20
    #define BOARD_SELECT                            BOARD_TC123X_EVK_C1T415A20
#endif

///////////////////////// UI Configuration ////////////////////////////////////////////////////
#define UI_LED_ENABLE      1
#define UI_KEYBOARD_ENABLE 0

////////////////////////// Clock  C/////////////////////////////////
#define CLOCK_SYS_CLOCK_HZ 48000000

/////////////////// DEEP SAVE FLG //////////////////////////////////
#if (CHIP_TYPE == CHIP_TYPE_TC321X)
    #define USED_DEEP_ANA_REG               PM_ANA_REG_POWER_ON_CLR_BUF1
#else
    #define USED_DEEP_ANA_REG               DEEP_ANA_REG0 //u8,can save 8 bit info when deep
#endif
#define LOW_BATT_FLG BIT(0) //if 1: low battery

///////////////////////// HCI / LE Feature Switches (APP_LE_*) //////////////////////////
// App-level switches used by app_hci.c / app.c. The defaults map to the stack LL
// feature macros so the app_hci command tables always stay in sync with the command
// handlers compiled in hci_cmd.c. Override any macro here (or via -D) to trim the
// corresponding feature in this application.

#define BQB_TEST_EN 1

#ifndef APP_LE_DATA_LENGTH_EXTENSION_EN
#define APP_LE_DATA_LENGTH_EXTENSION_EN               0
#endif
#ifndef APP_LE_2M_PHY_EN
#define APP_LE_2M_PHY_EN                              0
#endif
#ifndef APP_LE_CODED_PHY_EN
#define APP_LE_CODED_PHY_EN                           0
#endif
#ifndef APP_LE_PRIVACY_EN
#define APP_LE_PRIVACY_EN                             0
#endif
#ifndef APP_LE_EXTENDED_ADV_EN
#define APP_LE_EXTENDED_ADV_EN                        0
#endif
#ifndef APP_LE_PERIODIC_ADV_EN
#define APP_LE_PERIODIC_ADV_EN                        0
#endif
#ifndef APP_LE_EXTENDED_SCAN_EN
#define APP_LE_EXTENDED_SCAN_EN                      0
#endif
#ifndef APP_LE_EXTENDED_INIT_EN
#define APP_LE_EXTENDED_INIT_EN                       0
#endif
#ifndef APP_LE_PERIODIC_ADV_SYNC_EN
#define APP_LE_PERIODIC_ADV_SYNC_EN                   0
#endif
#ifndef APP_LE_PAST_EN
#define APP_LE_PAST_EN                                0
#endif
#ifndef APP_LE_P256KEY_EN
#define APP_LE_P256KEY_EN                             0
#endif
#ifndef APP_LE_PING_AUTH_PAYLOAD_TIMEOUT_EN
#define APP_LE_PING_AUTH_PAYLOAD_TIMEOUT_EN           0
#endif
#ifndef APP_LE_RPA_ADV_DATA_RELATED_ADDRESS_CHANGE_EN
#define APP_LE_RPA_ADV_DATA_RELATED_ADDRESS_CHANGE_EN 0
#endif
#ifndef APP_LE_CSA2_EN
#define APP_LE_CSA2_EN                                0
#endif
#ifndef APP_HCI_FLOW_CTRL_EN
#define APP_HCI_FLOW_CTRL_EN                          0
#endif


#include "../common/default_config.h"
