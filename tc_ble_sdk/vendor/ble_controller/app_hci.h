/********************************************************************************************************
 * @file    app_hci.h
 *
 * @brief   App-side HCI header for the controller project.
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

#include "stack/ble/hci/hci.h"   // shared HCI interface (stack-owned)

// App-level HCI/LE feature switches (APP_LE_*) are defined in app_config.h.
// They enable/disable the command entries of the app_hci tables; the defaults
// map to the stack LL feature macros so the tables always match the handlers
// compiled in hci_cmd.c. Override any macro in app_config.h to trim features.

// app_hci module exports (not part of the stack hci.h interface)
u8 hci_findTxPowerIndex(void);
u8 hci_findTxPowerMaxIndex(void);
