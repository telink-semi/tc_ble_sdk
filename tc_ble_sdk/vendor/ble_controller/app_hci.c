/********************************************************************************************************
 * @file    app_hci.c
 *
 * @brief   This is the source file for BLE SDK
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
#include "tl_common.h"
#include "drivers.h"
#include "stack/ble/controller/ble_controller.h"
#include "static_assert.h"
#include "app_cmd_table.h"
#include "app_hci.h"

// App-side HCI implementation (controller project).
// - the shared HCI interface/types come from stack/ble/hci/hci.h (see app_hci.h)
// - the two-level command tables below are owned by this module: enable/disable
//   entries via the APP_LE_* switches in app_config.h
// - the command handlers are implemented in stack/ble/hci/hci_cmd.c

/**
 * @brief Mapping between expected TX power (dBm) and the RF power level index.
 */
typedef struct {
    s8 expect;
    RF_PowerTypeDef actual;
} hci_txPowerTbl_t;

#if (CHIP_TYPE == CHIP_TYPE_825x)
const hci_txPowerTbl_t hci_txPowerTbl[] = {
    /*VBAT*/
    {11 ,RF_POWER_P10p46dBm },  //  11.3 dbm
    {10 ,RF_POWER_P9p81dBm },  //  10.1 dbm
    { 9 ,RF_POWER_P8p97dBm },  //   8.9 dbm
    { 8 ,RF_POWER_P8p13dBm },  //   8.2 dbm
    { 7 ,RF_POWER_P7p02dBm },  //   7.4 dbm
    { 6 ,RF_POWER_P6p14dBm },  //   6.5 dbm
    { 5 ,RF_POWER_P5p13dBm },  //   5.3 dbm
    { 4 ,RF_POWER_P3p94dBm },  //   4.0 dbm
    { 3 ,RF_POWER_P3p01dBm }, /* 2.9 dbm */  //RF_POWER_P3dBm = RF_POWER_P2p93dBm,
    { 2 ,RF_POWER_P1p99dBm },  //   2.1 dbm
    { 1 ,RF_POWER_P0p90dBm },  //   1.3 dbm
    { 0 ,RF_POWER_P0p04dBm }, /* -0.3 dbm */  //RF_POWER_P0dBm = RF_POWER_N0p28dBm,
    { -1 ,RF_POWER_N0p97dBm },  //  -1.2 dbm
    { -2 ,RF_POWER_N1p89dBm },  //  -2.2 dbm
    { -3 ,RF_POWER_N3p03dBm },  //  -3.5 dbm
    { -4 ,RF_POWER_N3p61dBm },  //  -4.3 dbm
    { -5 ,RF_POWER_N5p03dBm },  //  -5.0 dbm
    { -6 ,RF_POWER_N5p81dBm },  //  -5.9 dbm
    { -7 ,RF_POWER_N6p67dBm },  //  -6.8 dbm
    { -8 ,RF_POWER_N7p65dBm },  //  -7.9 dbm
    { -9 ,RF_POWER_N8p65dBm },  //  -9.1 dbm
    { -11 ,RF_POWER_N11p4dBm },  //   -10.7 dbm
    { -13 ,RF_POWER_N13p29dBm },  //  -12.6 dbm
    { -16 ,RF_POWER_N15p88dBm },  //  -15.0 dbm
    { -19 ,RF_POWER_N19p27dBm },  //  -18.4 dbm
    { -25 ,RF_POWER_N25p18dBm },  //  -24.3 dbm
    { -30 ,RF_POWER_N30dBm },  //  -30 dbm
    { -50 ,RF_POWER_N50dBm },  //  -50 dbm
};
#elif (CHIP_TYPE == CHIP_TYPE_827x)
const hci_txPowerTbl_t hci_txPowerTbl[] = {
    /*VBAT*/
    {11 ,RF_POWER_P11p26dBm },  //  11.3 dbm
    {10 ,RF_POWER_P10p05dBm },  //  10.1 dbm
    { 9 ,RF_POWER_P8p92dBm },  //   8.9 dbm
    { 8 ,RF_POWER_P8p20dBm },  //   8.2 dbm
    { 7 ,RF_POWER_P7p37dBm },  //   7.4 dbm
    { 6 ,RF_POWER_P6p45dBm },  //   6.5 dbm
    { 5 ,RF_POWER_P5p33dBm },  //   5.3 dbm
    { 4 ,RF_POWER_P3p99dBm },  //   4.0 dbm
    { 3 ,RF_POWER_P2p93dBm }, /* 2.9 dbm */  //RF_POWER_P3dBm = RF_POWER_P2p93dBm,
    { 2 ,RF_POWER_P2p10dBm },  //   2.1 dbm
    { 1 ,RF_POWER_P1p25dBm },  //   1.3 dbm
    { 0 ,RF_POWER_N0p28dBm }, /* -0.3 dbm */  //RF_POWER_P0dBm = RF_POWER_N0p28dBm,
    { -1 ,RF_POWER_N1p21dBm },  //  -1.2 dbm
    { -2 ,RF_POWER_N2p23dBm },  //  -2.2 dbm
    { -3 ,RF_POWER_N3p48dBm },  //  -3.5 dbm
    { -4 ,RF_POWER_N4p18dBm },  //  -4.3 dbm
    { -5 ,RF_POWER_N4p97dBm },  //  -5.0 dbm
    { -6 ,RF_POWER_N5p85dBm },  //  -5.9 dbm
    { -7 ,RF_POWER_N6p83dBm },  //  -6.8 dbm
    { -8 ,RF_POWER_N7p88dBm },  //  -7.9 dbm
    { -9 ,RF_POWER_N9p14dBm },  //  -9.1 dbm
    { -11 ,RF_POWER_N10p70dBm },  //   -10.7 dbm
    { -12 ,RF_POWER_N12p57dBm },  //  -12.6 dbm
    { -15 ,RF_POWER_N15p01dBm },  //  -15.0 dbm
    { -18 ,RF_POWER_N18p40dBm },  //  -18.4 dbm
    { -24 ,RF_POWER_N24p28dBm },  //  -24.3 dbm
    { -30 ,RF_POWER_N30dBm },  //  -30 dbm
    { -50 ,RF_POWER_N50dBm },  //  -50 dbm
};
#elif (CHIP_TYPE == CHIP_TYPE_TC321X)
const hci_txPowerTbl_t hci_txPowerTbl[] = {
    /*VBAT*/
    {10 ,RF_POWER_P10p00dBm },  //  10.2 dbm
    { 9 ,RF_POWER_P9p00dBm },  //   9.0 dbm
    { 8 ,RF_POWER_P8p00dBm },  //   8.3 dbm
    { 7 ,RF_POWER_P7p00dBm },  //   7.0 dbm
    { 6 ,RF_POWER_P6p00dBm },  //   6.4 dbm
    { 5 ,RF_POWER_P5p00dBm },  //   5.5 dbm
    { 4 ,RF_POWER_P4p00dBm },  //   4.0 dbm
    { 3 ,RF_POWER_P3p00dBm }, /* 2.9 dbm */  //RF_POWER_P3dBm = RF_POWER_P2p93dBm,
    { 2 ,RF_POWER_P2p00dBm },  //   2.0 dbm
    { 1 ,RF_POWER_P1p00dBm },  //   1.3 dbm
    { 0 ,RF_POWER_P0p00dBm }, /* -0.2 dbm */  //RF_POWER_P0dBm = RF_POWER_N0p28dBm,
    { -1 ,RF_POWER_N1p00dBm },  //  -1.2 dbm
    { -2 ,RF_POWER_N2p00dBm },  //  -2.3 dbm
    { -3 ,RF_POWER_N3p00dBm },  //  -3.5 dbm
    { -4 ,RF_POWER_N4p00dBm },  //  -4.2 dbm
    { -5 ,RF_POWER_N5p00dBm },  //  -5.0 dbm
    { -6 ,RF_POWER_N6p50dBm },  //  -6.5 dbm
    { -7 ,RF_POWER_N6p50dBm },  //  -6.8 dbm
    { -8 ,RF_POWER_N8p00dBm },  //  -8.0 dbm
    { -9 ,RF_POWER_N9p00dBm },  //  -9.3 dbm
    { -11 ,RF_POWER_N10p50dBm },  //    -10.8 dbm
    { -12 ,RF_POWER_N12p50dBm },  //  -12.8 dbm
    { -15 ,RF_POWER_N16p00dBm },  //  -16.0 dbm
    { -18 ,RF_POWER_N19p50dBm },  //  -19.5 dbm
    { -24 ,RF_POWER_N28p50dBm },  //  -25.5 dbm
    { -30 ,RF_POWER_N28p50dBm },  //  -30 dbm
    { -50 ,RF_POWER_N40dBm },  //  -50 dbm
};
#elif (CHIP_TYPE == CHIP_TYPE_TC123X)
const hci_txPowerTbl_t hci_txPowerTbl[] = {
    /*VBAT*/
    {10 ,RF_POWER_P10p00dBm}, /**< 10.0 dbm */
    //{10   ,RF_POWER_P9p50dBm},  /**<  9.5 dbm */
    {9 ,RF_POWER_P9p00dBm}, /**< 9.0 dbm */
    //{10   ,RF_POWER_P8p50dBm},  /**<  8.5 dbm */
    {8 ,RF_POWER_P8p00dBm}, /**< 8.0 dbm */
    //{10   ,RF_POWER_P7p75dBm},  /**<  7.75 dbm */
    //{10   ,RF_POWER_P7p50dBm},  /**<  7.5 dbm */
    //{10   ,RF_POWER_P7p25dBm},  /**<  7.25 dbm */
    {7 ,RF_POWER_P7p00dBm}, /**< 7.0 dbm */
    //{10   ,RF_POWER_P6p50dBm},  /**<  6.5 dbm */
    {6 ,RF_POWER_P6p00dBm}, /**< 6.0 dbm */
    //{10   ,RF_POWER_P5p50dBm},  /**<  5.5 dbm */
    {5 ,RF_POWER_P5p00dBm}, /**< 5.0 dbm */
    //{10   ,RF_POWER_P4p50dBm},  /**<  4.5 dbm */
    {4 ,RF_POWER_P4p00dBm}, /**< 4.0 dbm */
    //{10   ,RF_POWER_P3p50dBm},  /**<  3.5 dbm */
    //{10   ,RF_POWER_P3p25dBm},    /**<  3.25 dbm */
    {3 ,RF_POWER_P3p00dBm}, /**< 3.0 dbm */
    //{3    ,RF_POWER_P2p50dBm},    /**<  2.5 dbm */
    {2 ,RF_POWER_P2p00dBm}, /**< 2.0 dbm */
    //{2    ,RF_POWER_P1p50dBm},    /**<  1.5 dbm */
    {1 ,RF_POWER_P1p00dBm}, /**< 1.0 dbm */
    {0 ,RF_POWER_P0p50dBm}, /**< 0.5 dbm */
    //{0    ,RF_POWER_P0p00dBm},    /**<  0.0 dbm */
    //{0    ,RF_POWER_N0p50dBm},    /**< -0.5 dbm */
    {-1 ,RF_POWER_N1p00dBm}, /**< -1.0 dbm */
    {-2 ,RF_POWER_N2p00dBm}, /**< -2.0 dbm */
    {-3 ,RF_POWER_N2p50dBm}, /**< -2.5 dbm */
    {-4 ,RF_POWER_N3p50dBm}, /**< -3.5 dbm */
    {-5 ,RF_POWER_N4p50dBm}, /**< -4.5 dbm */
    {-6 ,RF_POWER_N6p00dBm}, /**< -6.0 dbm */
    {-8 ,RF_POWER_N7p50dBm}, /**< -7.5 dbm */
    {-9 ,RF_POWER_N9p00dBm}, /**< -9.0 dbm */
    {-11 ,RF_POWER_N10p50dBm}, /**<-10.5 dbm */
    {-13 ,RF_POWER_N13p00dBm}, /**<-13.0 dbm */
    {-17 ,RF_POWER_N16p05dBm}, /**<-16.5 dbm */
    {-22 ,RF_POWER_N22p00dBm}, /**<-22.0 dbm */
    {-50 ,RF_POWER_N48p00dBm }, /**<-50.0 dbm */
};
#endif
u8 hci_findTxPowerIndex(void)
{
    extern unsigned char txPower_index;

    for (int i=0; i<(sizeof(hci_txPowerTbl)>>1); i++)
    {
        if (txPower_index == hci_txPowerTbl[i].actual)
        {
            return hci_txPowerTbl[i].expect;
        }
    }
    return 0xFF;
}

ble_sts_t hci_SetTxPowerIndex_ext(s8 power)
{
    extern unsigned char txPower_index;

    for (int i=0; i<(sizeof(hci_txPowerTbl)>>1); i++)
    {
        if (power == hci_txPowerTbl[i].expect)
        {
            rf_set_power_level_index(hci_txPowerTbl[i].actual);
            return BLE_SUCCESS;
        }
    }
    return HCI_ERR_INVALID_HCI_CMD_PARAMS;
}

u8 hci_findTxPowerMaxIndex(void)
{
    return hci_txPowerTbl[0].expect;
}

//////////////////////////////////////////////////////////////////////////////////
//  OGF(0x3F): Vendor specific commands (Telink)
//////////////////////////////////////////////////////////////////////////////////

void hci_cmd_handle_telink_read_reg(u16 opcode, const u8 *p_param)
{
    const u8 *cmdPara = p_param;
    u8 para[72] = {0};
    u8 resultLen = 0;
    u8 eventCode = HCI_EVT_CMD_COMPLETE;
    u8 ocf = (u8)(opcode & 0xFF);
    u8 ogf = (u8)((opcode >> 8) & 0xFF);
    u8 result;

    //  01 read register
    u8 type = cmdPara[0];  //0 for digital 1 for analog
    if (type==0)
    {
        u16 addr = (cmdPara[2]<<8) + cmdPara[1] + 0x800000;
        result = read_reg8(addr);
    }
    else
        result = analog_read(cmdPara[1]);
    resultLen = hci_cmdComplete_evt(1, ocf, ogf, 1, &result, para);
    HCI_CMD_SEND_EVT(eventCode, para, resultLen);
}

void hci_cmd_handle_telink_write_reg(u16 opcode, const u8 *p_param)
{
    const u8 *cmdPara = p_param;
    u8 status = BLE_SUCCESS;
    u8 para[72] = {0};
    u8 resultLen = 0;
    u8 eventCode = HCI_EVT_CMD_COMPLETE;
    u8 ocf = (u8)(opcode & 0xFF);
    u8 ogf = (u8)((opcode >> 8) & 0xFF);

    //  02 write register
    u8 type = cmdPara[0];  //0 for digital 1 for analog
    u8 value = cmdPara[3];
    if (type==0)
    {
        u16 addr = (cmdPara[2]<<8) + cmdPara[1] + 0x800000;
        write_reg8(addr,value);
    }
    else
        analog_write(cmdPara[1],value);
    resultLen = hci_cmdComplete_evt(1, ocf, ogf, 1, &status, para);
    HCI_CMD_SEND_EVT(eventCode, para, resultLen);
}

void hci_cmd_handle_telink_set_tx_pwr(u16 opcode, const u8 *p_param)
{
    const u8 *cmdPara = p_param;
    u8 status = BLE_SUCCESS;
    u8 para[72] = {0};
    u8 resultLen = 0;
    u8 eventCode = HCI_EVT_CMD_COMPLETE;
    u8 ocf = (u8)(opcode & 0xFF);
    u8 ogf = (u8)((opcode >> 8) & 0xFF);

    //  03 set rf tx power
    u8 power = cmdPara[0];
    rf_set_power_level_index(power);
    resultLen = hci_cmdComplete_evt(1, ocf, ogf, 1, &status, para);
    HCI_CMD_SEND_EVT(eventCode, para, resultLen);
}

void hci_cmd_handle_telink_reboot_mcu(u16 opcode, const u8 *p_param)
{
    (void)p_param;
    (void)opcode;

    //  04 reboot MCU
    start_reboot();  //No hci cmd complete return parameters.
}


_attribute_ble_data_retention_ blc_hci_user_handler_t blc_hci_user_handler = 0;


// one table entry initializer; cmd_name is stripped when HCI_CMD_LOG_EN == 0
#if (HCI_CMD_LOG_EN)
#define HCI_CMD_ENTRY(ogf, ocf, handler, name)  { HCI_OPCODE_VALUE(ogf, ocf), handler, name },
#else
#define HCI_CMD_ENTRY(ogf, ocf, handler, name)  { HCI_OPCODE_VALUE(ogf, ocf), handler },
#endif

//////////////////////////////////////////////////////////////////////////////////
// OCF sub-tables (sorted by OCF ascending, one entry per command), exposed to
// users so that new commands can be appended by editing the tables in hci.c
const hci_ocf_cmd_t hci_link_ctrl_ocf_table[] = {
    HCI_CMD_ENTRY(HCI_OGF_LINK_CONTROL, HCI_CMD_INQUIRY, hci_cmd_handle_inquiry, "Inquiry") // @suppress("Symbol is not resolved")
    HCI_CMD_ENTRY(HCI_OGF_LINK_CONTROL, HCI_CMD_DISCONNECT, hci_cmd_handle_disconnect, "Disconnect")
    HCI_CMD_ENTRY(HCI_OGF_LINK_CONTROL, HCI_CMD_READ_REMOTE_NAME_REQ, hci_cmd_handle_read_remote_name_req, "Read Remote Name Request")
    HCI_CMD_ENTRY(HCI_OGF_LINK_CONTROL, HCI_CMD_READ_REMOTE_VER_INFO, hci_cmd_handle_read_remote_ver_info, "Read Remote Version Information")
};

const hci_ocf_cmd_t hci_cbc_ocf_table[] = {
    HCI_CMD_ENTRY(HCI_OGF_CONTROLLER_BASEBAND, HCI_CMD_SET_EVENT_MASK, hci_cmd_handle_set_event_mask, "Set Event Mask")
    HCI_CMD_ENTRY(HCI_OGF_CONTROLLER_BASEBAND, HCI_CMD_RESET, hci_cmd_handle_reset, "Reset")
    HCI_CMD_ENTRY(HCI_OGF_CONTROLLER_BASEBAND, HCI_CMD_SET_EVT_MASK_PAGE_2, hci_cmd_handle_set_evt_mask_page_2, "Set Event Mask Page 2")

    HCI_CMD_ENTRY(HCI_OGF_CONTROLLER_BASEBAND, HCI_CMD_DELETE_STORED_LINK_KEY, hci_cmd_handle_empty, "Delete Stored Link Key")
    HCI_CMD_ENTRY(HCI_OGF_CONTROLLER_BASEBAND, HCI_CMD_READ_TX_POWER_LEVEL, hci_cmd_handle_empty, "Read Tx Power Level")
#if (APP_LE_PING_AUTH_PAYLOAD_TIMEOUT_EN)
    HCI_CMD_ENTRY(HCI_OGF_CONTROLLER_BASEBAND, HCI_CMD_READ_AUTH_PAYLOAD_TIMEOUT, hci_cmd_handle_read_auth_payload_timeout, "Read Authenticated Payload Timeout")
    HCI_CMD_ENTRY(HCI_OGF_CONTROLLER_BASEBAND, HCI_CMD_WRITE_AUTH_PAYLOAD_TIMEOUT, hci_cmd_handle_write_auth_payload_timeout, "Write Authenticated Payload Timeout")
#endif
#if APP_HCI_FLOW_CTRL_EN
    HCI_CMD_ENTRY(HCI_OGF_CONTROLLER_BASEBAND, HCI_CMD_SET_CONTROLLER_TO_HOST_FLOW_CTRL, hci_cmd_handle_set_ctrl_to_host_flow_ctrl, "Set Controller To Host Flow Control")
    HCI_CMD_ENTRY(HCI_OGF_CONTROLLER_BASEBAND, HCI_CMD_HOST_BUF_SIZE, hci_cmd_handle_host_buf_size, "Host Buffer Size")
    HCI_CMD_ENTRY(HCI_OGF_CONTROLLER_BASEBAND, HCI_CMD_HOST_NUM_OF_COMPLETE_PACKETS, hci_cmd_handle_host_num_of_complete_packets, "Host Number Of Completed Packets")
#endif
    HCI_CMD_ENTRY(HCI_OGF_CONTROLLER_BASEBAND, HCI_CMD_SET_EVENT_FILTER, hci_cmd_handle_br_edr_stub, "Set Event Filter")
    HCI_CMD_ENTRY(HCI_OGF_CONTROLLER_BASEBAND, HCI_CMD_WRITE_PIN_TYPE, hci_cmd_handle_br_edr_stub, "Write Pin Type")
    HCI_CMD_ENTRY(HCI_OGF_CONTROLLER_BASEBAND, HCI_CMD_CREATE_NEW_UINT_KEY, hci_cmd_handle_br_edr_stub, "Create New Unit Key")
    HCI_CMD_ENTRY(HCI_OGF_CONTROLLER_BASEBAND, HCI_CMD_WRITE_CONNECTION_ACCEPT_TIMEOUT, hci_cmd_handle_br_edr_stub, "Write Connection Accept Timeout")
    HCI_CMD_ENTRY(HCI_OGF_CONTROLLER_BASEBAND, HCI_CMD_WRITE_PAGE_TIMEOUT, hci_cmd_handle_br_edr_stub, "Write Page Timeout")
    HCI_CMD_ENTRY(HCI_OGF_CONTROLLER_BASEBAND, HCI_CMD_WRITE_SCAN_ENABLE, hci_cmd_handle_br_edr_stub, "Write Scan Enable")
    HCI_CMD_ENTRY(HCI_OGF_CONTROLLER_BASEBAND, HCI_CMD_WRITE_PAGE_SCAN_ACTIVITY, hci_cmd_handle_br_edr_stub, "Write Page Scan Activity")
    HCI_CMD_ENTRY(HCI_OGF_CONTROLLER_BASEBAND, HCI_CMD_WRITE_INQUIRY_SCAN_ACTIVITY, hci_cmd_handle_br_edr_stub, "Write Inquiry Scan Activity")
    HCI_CMD_ENTRY(HCI_OGF_CONTROLLER_BASEBAND, HCI_CMD_WRITE_AUTHENTICATION_ENABLE, hci_cmd_handle_br_edr_stub, "Write Authentication Enable")
    HCI_CMD_ENTRY(HCI_OGF_CONTROLLER_BASEBAND, HCI_CMD_WRITE_CLASS_OF_DEVICE, hci_cmd_handle_br_edr_stub, "Write Class Of Device")
    HCI_CMD_ENTRY(HCI_OGF_CONTROLLER_BASEBAND, HCI_CMD_WRITE_VOICE_SETTING, hci_cmd_handle_br_edr_stub, "Write Voice Setting")
    HCI_CMD_ENTRY(HCI_OGF_CONTROLLER_BASEBAND, HCI_CMD_WRITE_NUM_BROADCAST_RETRANSMISSIONS, hci_cmd_handle_br_edr_stub, "Write Number Of Broadcast Retransmissions")
    HCI_CMD_ENTRY(HCI_OGF_CONTROLLER_BASEBAND, HCI_CMD_WRITE_HOLD_MODE_ACTIVITY, hci_cmd_handle_br_edr_stub, "Write Hold Mode Activity")
    HCI_CMD_ENTRY(HCI_OGF_CONTROLLER_BASEBAND, HCI_CMD_SET_CONTROLLER_TO_HOST_FLOW_CTRL, hci_cmd_handle_br_edr_stub, "Set Controller To Host Flow Control")
    HCI_CMD_ENTRY(HCI_OGF_CONTROLLER_BASEBAND, HCI_CMD_HOST_BUF_SIZE, hci_cmd_handle_br_edr_stub, "Host Buffer Size")
    HCI_CMD_ENTRY(HCI_OGF_CONTROLLER_BASEBAND, HCI_CMD_WRITE_CURRENT_IAC_LAP, hci_cmd_handle_br_edr_stub, "Write Current IAC LAP")
    HCI_CMD_ENTRY(HCI_OGF_CONTROLLER_BASEBAND, HCI_CMD_WRITE_INQUIRY_SCAN_TYPE, hci_cmd_handle_br_edr_stub, "Write Inquiry Scan Type")
    HCI_CMD_ENTRY(HCI_OGF_CONTROLLER_BASEBAND, HCI_CMD_WRITE_INQUIRY_MODE, hci_cmd_handle_br_edr_stub, "Write Inquiry Mode")
    HCI_CMD_ENTRY(HCI_OGF_CONTROLLER_BASEBAND, HCI_CMD_WRITE_PAGE_SCAN_TYPE, hci_cmd_handle_br_edr_stub, "Write Page Scan Type")

};

 const hci_ocf_cmd_t hci_ip_ocf_table[] = {
    HCI_CMD_ENTRY(HCI_OGF_INFORMATIONAL, HCI_CMD_READ_LOCAL_VER_INFO, hci_cmd_handle_read_local_ver_info, "Read Local Version Information")
    HCI_CMD_ENTRY(HCI_OGF_INFORMATIONAL, HCI_CMD_READ_LOCAL_SUPPORTED_CMDS, hci_cmd_handle_read_local_supported_cmds, "Read Local Supported Commands")
    HCI_CMD_ENTRY(HCI_OGF_INFORMATIONAL, HCI_CMD_READ_LOCAL_SUPPORTED_FEATURES, hci_cmd_handle_read_local_supported_features, "Read Local Supported Features")
    HCI_CMD_ENTRY(HCI_OGF_INFORMATIONAL, HCI_CMD_READ_EXTENDED_LOCAL_SUPPORTED_FEATURES, hci_cmd_handle_read_extended_local_supported_features, "Read Extended Local Supported Features")
    HCI_CMD_ENTRY(HCI_OGF_INFORMATIONAL, HCI_CMD_READ_BUFFER_SIZE_COMMAND, hci_cmd_handle_read_buffer_size_command, "Read Buffer Size")
    HCI_CMD_ENTRY(HCI_OGF_INFORMATIONAL, HCI_CMD_READ_BD_ADDR, hci_cmd_handle_read_bd_addr, "Read BD Addr")
};


const hci_ocf_cmd_t hci_sp_ocf_table[] = {
    HCI_CMD_ENTRY(HCI_OGF_STATUS_PARAMETERS, HCI_CMD_READ_RSSI, hci_cmd_handle_read_rssi, "Read RSSI")
};


const hci_ocf_cmd_t hci_le_ocf_table[] = {
    HCI_CMD_ENTRY(HCI_OGF_LE_CONTROLLER, HCI_CMD_LE_SET_EVENT_MASK, hci_cmd_handle_le_set_event_mask, "LE Set Event Mask")
    HCI_CMD_ENTRY(HCI_OGF_LE_CONTROLLER, HCI_CMD_LE_READ_BUF_SIZE, hci_cmd_handle_le_read_buf_size, "LE Read Buffer Size")
    HCI_CMD_ENTRY(HCI_OGF_LE_CONTROLLER, HCI_CMD_LE_READ_LOCAL_SUPPORTED_FEATURES, hci_cmd_handle_le_read_local_supported_features, "LE Read Local Supported Features")
    HCI_CMD_ENTRY(HCI_OGF_LE_CONTROLLER, HCI_CMD_LE_SET_RANDOM_ADDR, hci_cmd_handle_le_set_random_addr, "LE Set Random Address")
    HCI_CMD_ENTRY(HCI_OGF_LE_CONTROLLER, HCI_CMD_LE_SET_ADVERTISE_PARAMETERS, hci_cmd_handle_le_set_advertise_parameters, "LE Set Advertising Parameters")
    HCI_CMD_ENTRY(HCI_OGF_LE_CONTROLLER, HCI_CMD_LE_READ_ADVERTISING_CHANNEL_TX_POWER, hci_cmd_handle_le_read_advertising_channel_tx_power, "LE Read Advertising Channel Tx Power")
    HCI_CMD_ENTRY(HCI_OGF_LE_CONTROLLER, HCI_CMD_LE_SET_ADVERTISE_DATA, hci_cmd_handle_le_set_advertise_data, "LE Set Advertising Data")
    HCI_CMD_ENTRY(HCI_OGF_LE_CONTROLLER, HCI_CMD_LE_SET_SCAN_RSP_DATA, hci_cmd_handle_le_set_scan_rsp_data, "LE Set Scan Response Data")
    HCI_CMD_ENTRY(HCI_OGF_LE_CONTROLLER, HCI_CMD_LE_SET_ADVERTISE_ENABLE, hci_cmd_handle_le_set_advertise_enable, "LE Set Advertising Enable")
    HCI_CMD_ENTRY(HCI_OGF_LE_CONTROLLER, HCI_CMD_LE_SET_SCAN_PARAMETERS, hci_cmd_handle_le_set_scan_parameters, "LE Set Scan Parameters")
    HCI_CMD_ENTRY(HCI_OGF_LE_CONTROLLER, HCI_CMD_LE_SET_SCAN_ENABLE, hci_cmd_handle_le_set_scan_enable, "LE Set Scan Enable")
    HCI_CMD_ENTRY(HCI_OGF_LE_CONTROLLER, HCI_CMD_LE_CREATE_CONNECTION, hci_cmd_handle_le_create_connection, "LE Create Connection")
    HCI_CMD_ENTRY(HCI_OGF_LE_CONTROLLER, HCI_CMD_LE_CREATE_CONNECTION_CANCEL, hci_cmd_handle_le_create_connection_cancel, "LE Create Connection Cancel")
    HCI_CMD_ENTRY(HCI_OGF_LE_CONTROLLER, HCI_CMD_LE_READ_WHITE_LIST_SIZE, hci_cmd_handle_le_read_white_list_size, "LE Read White List Size")
    HCI_CMD_ENTRY(HCI_OGF_LE_CONTROLLER, HCI_CMD_LE_CLEAR_WHITE_LIST, hci_cmd_handle_le_clear_white_list, "LE Clear White List")
    HCI_CMD_ENTRY(HCI_OGF_LE_CONTROLLER, HCI_CMD_LE_ADD_DEVICE_TO_WHITE_LIST, hci_cmd_handle_le_add_device_to_white_list, "LE Add Device To White List")
    HCI_CMD_ENTRY(HCI_OGF_LE_CONTROLLER, HCI_CMD_LE_REMOVE_DEVICE_FROM_WL, hci_cmd_handle_le_remove_device_from_wl, "LE Remove Device From White List")
    HCI_CMD_ENTRY(HCI_OGF_LE_CONTROLLER, HCI_CMD_LE_CONNECTION_UPDATE, hci_cmd_handle_le_connection_update, "LE Connection Update")
    HCI_CMD_ENTRY(HCI_OGF_LE_CONTROLLER, HCI_CMD_LE_SET_HOST_CHANNEL_CLASSIFICATION, hci_cmd_handle_le_set_host_channel_classification, "LE Set Host Channel Classification")
    HCI_CMD_ENTRY(HCI_OGF_LE_CONTROLLER, HCI_CMD_LE_READ_CHANNEL_MAP, hci_cmd_handle_le_read_channel_map, "LE Read Channel Map")
    HCI_CMD_ENTRY(HCI_OGF_LE_CONTROLLER, HCI_CMD_LE_READ_REMOTE_USED_FEATURES, hci_cmd_handle_le_read_remote_used_features, "LE Read Remote Used Features")
    HCI_CMD_ENTRY(HCI_OGF_LE_CONTROLLER, HCI_CMD_LE_ENCRYPT, hci_cmd_handle_le_encrypt, "LE Encrypt")
    HCI_CMD_ENTRY(HCI_OGF_LE_CONTROLLER, HCI_CMD_LE_RANDOM, hci_cmd_handle_le_random, "LE Random")
    HCI_CMD_ENTRY(HCI_OGF_LE_CONTROLLER, HCI_CMD_LE_START_ENCRYPTION, hci_cmd_handle_le_start_encryption, "LE Start Encryption")
    HCI_CMD_ENTRY(HCI_OGF_LE_CONTROLLER, HCI_CMD_LE_LONG_TERM_KEY_REQUESTED_REPLY, hci_cmd_handle_le_long_term_key_requested_reply, "LE Long Term Key Requested Reply")
    HCI_CMD_ENTRY(HCI_OGF_LE_CONTROLLER, HCI_CMD_LE_LONG_TERM_KEY_REQUESTED_NEGATIVE_REPLY, hci_cmd_handle_le_long_term_key_requested_negative_reply, "LE Long Term Key Requested Negative Reply")
    HCI_CMD_ENTRY(HCI_OGF_LE_CONTROLLER, HCI_CMD_LE_READ_SUPPORTED_STATES, hci_cmd_handle_le_read_supported_states, "LE Read Supported States")
    HCI_CMD_ENTRY(HCI_OGF_LE_CONTROLLER, HCI_CMD_LE_RECEIVER_TEST, hci_cmd_handle_le_receiver_test, "LE Receiver Test")
    HCI_CMD_ENTRY(HCI_OGF_LE_CONTROLLER, HCI_CMD_LE_TRANSMITTER_TEST, hci_cmd_handle_le_transmitter_test, "LE Transmitter Test")
    HCI_CMD_ENTRY(HCI_OGF_LE_CONTROLLER, HCI_CMD_LE_TEST_END, hci_cmd_handle_le_test_end, "LE Test End")
    HCI_CMD_ENTRY(HCI_OGF_LE_CONTROLLER, HCI_CMD_LE_REMOTE_CONNECTION_PARAM_REQ_REPLY, hci_cmd_handle_empty, "LE Remote Connection Parameter Request Reply")
    HCI_CMD_ENTRY(HCI_OGF_LE_CONTROLLER, HCI_CMD_LE_REMOTE_CONNECTION_PARAM_REQ_NEGATIVE_REPLY, hci_cmd_handle_empty, "LE Remote Connection Parameter Request Negative Reply")
#if APP_LE_DATA_LENGTH_EXTENSION_EN
    HCI_CMD_ENTRY(HCI_OGF_LE_CONTROLLER, HCI_CMD_LE_SET_DATA_LENGTH, hci_cmd_handle_le_set_data_length, "LE Set Data Length")
    HCI_CMD_ENTRY(HCI_OGF_LE_CONTROLLER, HCI_CMD_LE_READ_SUGGESTED_DEFAULT_DATA_LENGTH, hci_cmd_handle_le_read_suggested_default_data_length, "LE Read Suggested Default Data Length")
    HCI_CMD_ENTRY(HCI_OGF_LE_CONTROLLER, HCI_CMD_LE_WRITE_SUGGESTED_DEFAULT_DATA_LENGTH, hci_cmd_handle_le_write_suggested_default_data_length, "LE Write Suggested Default Data Length")
#endif
#if APP_LE_P256KEY_EN
    HCI_CMD_ENTRY(HCI_OGF_LE_CONTROLLER, HCI_CMD_LE_READ_LOCAL_P256_PUBLIC_KEY, hci_cmd_handle_le_read_local_p256_public_key, "LE Read Local P-256 Public Key")
    HCI_CMD_ENTRY(HCI_OGF_LE_CONTROLLER, HCI_CMD_LE_GENERATE_DHKEY, hci_cmd_handle_le_generate_dhkey, "LE Generate DHKey")
#endif
#if (1 || APP_LE_PRIVACY_EN) //TODO: The old RL design does not rely on this macro definition. "1 ||" will remove latter
    HCI_CMD_ENTRY(HCI_OGF_LE_CONTROLLER, HCI_CMD_LE_ADD_DEVICE_TO_RESOLVING_LIST, hci_cmd_handle_le_add_device_to_resolving_list, "LE Add Device To Resolving List")
    HCI_CMD_ENTRY(HCI_OGF_LE_CONTROLLER, HCI_CMD_LE_REMOVE_DEVICE_FROM_RESOLVING_LIST, hci_cmd_handle_le_remove_device_from_resolving_list, "LE Remove Device From Resolving List")
    HCI_CMD_ENTRY(HCI_OGF_LE_CONTROLLER, HCI_CMD_LE_CLEAR_RESOLVING_LIST, hci_cmd_handle_le_clear_resolving_list, "LE Clear Resolving List")
    HCI_CMD_ENTRY(HCI_OGF_LE_CONTROLLER, HCI_CMD_LE_READ_RESOLVING_LIST_SIZE, hci_cmd_handle_le_read_resolving_list_size, "LE Read Resolving List Size")
    HCI_CMD_ENTRY(HCI_OGF_LE_CONTROLLER, HCI_CMD_LE_READ_PEER_RESOLVABLE_ADDRESS, hci_cmd_handle_le_read_peer_resolvable_address, "LE Read Peer Resolvable Address")
    HCI_CMD_ENTRY(HCI_OGF_LE_CONTROLLER, HCI_CMD_LE_READ_LOCAL_RESOLVABLE_ADDRESS, hci_cmd_handle_le_read_local_resolvable_address, "LE Read Local Resolvable Address")
    HCI_CMD_ENTRY(HCI_OGF_LE_CONTROLLER, HCI_CMD_LE_SET_ADDRESS_RESOLUTION_ENABLE, hci_cmd_handle_le_set_address_resolution_enable, "LE Set Address Resolution Enable")
    HCI_CMD_ENTRY(HCI_OGF_LE_CONTROLLER, HCI_CMD_LE_SET_RESOLVABLE_PRIVATE_ADDRESS_TIMEOUT, hci_cmd_handle_le_set_resolvable_private_address_timeout, "LE Set Resolvable Private Address Timeout")
#endif
#if APP_LE_DATA_LENGTH_EXTENSION_EN
    HCI_CMD_ENTRY(HCI_OGF_LE_CONTROLLER, HCI_CMD_LE_READ_MAX_DATA_LENGTH, hci_cmd_handle_le_read_max_data_length, "LE Read Maximum Data Length")
#endif
#if (APP_LE_2M_PHY_EN || APP_LE_CODED_PHY_EN)
    HCI_CMD_ENTRY(HCI_OGF_LE_CONTROLLER, HCI_CMD_LE_READ_PHY, hci_cmd_handle_le_read_phy, "LE Read PHY")
    HCI_CMD_ENTRY(HCI_OGF_LE_CONTROLLER, HCI_CMD_LE_SET_DEFAULT_PHY, hci_cmd_handle_le_set_default_phy, "LE Set Default PHY")
    HCI_CMD_ENTRY(HCI_OGF_LE_CONTROLLER, HCI_CMD_LE_SET_PHY, hci_cmd_handle_le_set_phy, "LE Set PHY")
#endif
    HCI_CMD_ENTRY(HCI_OGF_LE_CONTROLLER, HCI_CMD_LE_ENHANCED_RECEIVER_TEST, hci_cmd_handle_le_enhanced_receiver_test, "LE Enhanced Receiver Test")
    HCI_CMD_ENTRY(HCI_OGF_LE_CONTROLLER, HCI_CMD_LE_ENHANCED_TRANSMITTER_TEST, hci_cmd_handle_le_enhanced_transmitter_test, "LE Enhanced Transmitter Test")
#if APP_LE_EXTENDED_ADV_EN
    HCI_CMD_ENTRY(HCI_OGF_LE_CONTROLLER, HCI_CMD_LE_SET_ADVERTISING_SET_RANDOM_ADDRESS, hci_cmd_handle_le_set_advertising_set_random_address, "LE Set Advertising Set Random Address")
    HCI_CMD_ENTRY(HCI_OGF_LE_CONTROLLER, HCI_CMD_LE_SET_EXTENDED_ADVERTISING_PARAMETERS, hci_cmd_handle_le_set_extended_advertising_parameters, "LE Set Extended Advertising Parameters")
    HCI_CMD_ENTRY(HCI_OGF_LE_CONTROLLER, HCI_CMD_LE_SET_EXTENDED_ADVERTISING_DATA, hci_cmd_handle_le_set_extended_advertising_data, "LE Set Extended Advertising Data")
    HCI_CMD_ENTRY(HCI_OGF_LE_CONTROLLER, HCI_CMD_LE_SET_EXTENDED_SCAN_RESPONSE_DATA, hci_cmd_handle_le_set_extended_scan_response_data, "LE Set Extended Scan Response Data")
    HCI_CMD_ENTRY(HCI_OGF_LE_CONTROLLER, HCI_CMD_LE_SET_EXTENDED_ADVERTISING_ENABLE, hci_cmd_handle_le_set_extended_advertising_enable, "LE Set Extended Advertising Enable")
    HCI_CMD_ENTRY(HCI_OGF_LE_CONTROLLER, HCI_CMD_LE_READ_MAXIMUM_ADVERTISING_DATA_LENGTH, hci_cmd_handle_le_read_maximum_advertising_data_length, "LE Read Maximum Advertising Data Length")
    HCI_CMD_ENTRY(HCI_OGF_LE_CONTROLLER, HCI_CMD_LE_READ_NUMBER_OF_SUPPORTED_ADVERTISING_SETS, hci_cmd_handle_le_read_number_of_supported_advertising_sets, "LE Read Number Of Supported Advertising Sets")
    HCI_CMD_ENTRY(HCI_OGF_LE_CONTROLLER, HCI_CMD_LE_REMOVE_ADVERTISING_SET, hci_cmd_handle_le_remove_advertising_set, "LE Remove Advertising Set")
    HCI_CMD_ENTRY(HCI_OGF_LE_CONTROLLER, HCI_CMD_LE_CLEAR_ADVERTISING_SETS, hci_cmd_handle_le_clear_advertising_sets, "LE Clear Advertising Sets")
#endif
#if APP_LE_PERIODIC_ADV_EN
    HCI_CMD_ENTRY(HCI_OGF_LE_CONTROLLER, HCI_CMD_LE_SET_PERIODIC_ADVERTISING_PARAMETERS, hci_cmd_handle_le_set_periodic_advertising_parameters, "LE Set Periodic Advertising Parameters")
    HCI_CMD_ENTRY(HCI_OGF_LE_CONTROLLER, HCI_CMD_LE_SET_PERIODIC_ADVERTISING_DATA, hci_cmd_handle_le_set_periodic_advertising_data, "LE Set Periodic Advertising Data")
    HCI_CMD_ENTRY(HCI_OGF_LE_CONTROLLER, HCI_CMD_LE_SET_PERIODIC_ADVERTISING_ENABLE, hci_cmd_handle_le_set_periodic_advertising_enable, "LE Set Periodic Advertising Enable")
#endif
#if (APP_LE_EXTENDED_SCAN_EN)
    HCI_CMD_ENTRY(HCI_OGF_LE_CONTROLLER, HCI_CMD_LE_SET_EXTENDED_SCAN_PARAMETERS, hci_cmd_handle_le_set_extended_scan_parameters, "LE Set Extended Scan Parameters")
    HCI_CMD_ENTRY(HCI_OGF_LE_CONTROLLER, HCI_CMD_LE_SET_EXTENDED_SCAN_ENABLE, hci_cmd_handle_le_set_extended_scan_enable, "LE Set Extended Scan Enable")
#endif
#if APP_LE_EXTENDED_INIT_EN
    HCI_CMD_ENTRY(HCI_OGF_LE_CONTROLLER, HCI_CMD_LE_EXTENDED_CREATE_CONNECTION, hci_cmd_handle_le_extended_create_connection, "LE Extended Create Connection")
#endif
#if APP_LE_PERIODIC_ADV_SYNC_EN
    HCI_CMD_ENTRY(HCI_OGF_LE_CONTROLLER, HCI_CMD_LE_PERIODIC_ADVERTISING_CREATE_SYNC, hci_cmd_handle_le_periodic_advertising_create_sync, "LE Periodic Advertising Create Sync")
    HCI_CMD_ENTRY(HCI_OGF_LE_CONTROLLER, HCI_CMD_LE_PERIODIC_ADVERTISING_CREATE_SYNC_CANCEL, hci_cmd_handle_le_periodic_advertising_create_sync_cancel, "LE Periodic Advertising Create Sync Cancel")
    HCI_CMD_ENTRY(HCI_OGF_LE_CONTROLLER, HCI_CMD_LE_PERIODIC_ADVERTISING_TERMINATE_SYNC, hci_cmd_handle_le_periodic_advertising_terminate_sync, "LE Periodic Advertising Terminate Sync")
    HCI_CMD_ENTRY(HCI_OGF_LE_CONTROLLER, HCI_CMD_LE_ADD_DEVICE_TO_PERIODIC_ADVERTISER_LIST, hci_cmd_handle_le_add_device_to_periodic_advertiser_list, "LE Add Device To Periodic Advertiser List")
    HCI_CMD_ENTRY(HCI_OGF_LE_CONTROLLER, HCI_CMD_LE_REMOVE_DEVICE_FROM_PERIODIC_ADVERTISER_LIST, hci_cmd_handle_le_remove_device_from_periodic_advertiser_list, "LE Remove Device From Periodic Advertiser List")
    HCI_CMD_ENTRY(HCI_OGF_LE_CONTROLLER, HCI_CMD_LE_CLEAR_PERIODIC_ADVERTISER_LIST, hci_cmd_handle_le_clear_periodic_advertiser_list, "LE Clear Periodic Advertiser List")
    HCI_CMD_ENTRY(HCI_OGF_LE_CONTROLLER, HCI_CMD_LE_READ_PERIODIC_ADVERTISER_LIST_SIZE, hci_cmd_handle_le_read_periodic_advertiser_list_size, "LE Read Periodic Advertiser List Size")
#endif

    HCI_CMD_ENTRY(HCI_OGF_LE_CONTROLLER, HCI_CMD_LE_READ_TRANSMIT_POWER, hci_cmd_handle_le_read_transmit_power, "LE Read Transmit Power")

    HCI_CMD_ENTRY(HCI_OGF_LE_CONTROLLER, HCI_CMD_LE_READ_RF_PATH_COMPENSATION, hci_cmd_handle_empty, "LE Read RF Path Compensation")
    HCI_CMD_ENTRY(HCI_OGF_LE_CONTROLLER, HCI_CMD_LE_WRITE_RF_PATH_COMPENSATION, hci_cmd_handle_empty, "LE Write RF Path Compensation")
#if APP_LE_PRIVACY_EN
    HCI_CMD_ENTRY(HCI_OGF_LE_CONTROLLER, HCI_CMD_LE_SET_PRIVACY_MODE, hci_cmd_handle_le_set_privacy_mode, "LE Set Privacy Mode")
#endif
    HCI_CMD_ENTRY(HCI_OGF_LE_CONTROLLER, HCI_CMD_LE_RECEIVER_TEST_V3, hci_cmd_handle_empty, "LE Receiver Test V3")
    HCI_CMD_ENTRY(HCI_OGF_LE_CONTROLLER, HCI_CMD_LE_TRANSMITTER_TEST_V3, hci_cmd_handle_empty, "LE Transmitter Test V3")
#if APP_LE_AOA_AOD_EN
    HCI_CMD_ENTRY(HCI_OGF_LE_CONTROLLER, HCI_CMD_LE_SET_CONNECTIONLESS_CTE_TRANSMIT_PARAMETERS, hci_cmd_handle_le_set_connectionless_cte_transmit_parameters, "LE Set Connectionless CTE Transmit Parameters")
    HCI_CMD_ENTRY(HCI_OGF_LE_CONTROLLER, HCI_CMD_LE_SET_CONNECTIONLESS_CTE_TRANSMIT_ENABLE, hci_cmd_handle_le_set_connectionless_cte_transmit_enable, "LE Set Connectionless CTE Transmit Enable")
    HCI_CMD_ENTRY(HCI_OGF_LE_CONTROLLER, HCI_CMD_LE_SET_CONNECTIONLESS_IQ_SAMPLING_ENABLE, hci_cmd_handle_le_set_connectionless_iq_sampling_enable, "LE Set Connectionless IQ Sampling Enable")
#if (APP_LE_AOA_AOD_EN && APP_LE_CTE_RECEIVE_EN)
    HCI_CMD_ENTRY(HCI_OGF_LE_CONTROLLER, HCI_CMD_LE_SET_CONNECTION_CTE_RECEIVE_PARAMETERS, hci_cmd_handle_le_set_connection_cte_receive_parameters, "LE Set Connection CTE Receive Parameters")
#endif
#if (APP_LE_AOA_AOD_EN && APP_LE_CTE_RESPONSE_EN)
    HCI_CMD_ENTRY(HCI_OGF_LE_CONTROLLER, HCI_CMD_LE_SET_CONNECTION_CTE_TRANSMIT_PARAMETERS, hci_cmd_handle_le_set_connection_cte_transmit_parameters, "LE Set Connection CTE Transmit Parameters")
#endif
#if (APP_LE_AOA_AOD_EN && APP_LE_CTE_REQUEST_EN)
    HCI_CMD_ENTRY(HCI_OGF_LE_CONTROLLER, HCI_CMD_LE_CONNECTION_REQUEST_ENABLE, hci_cmd_handle_le_connection_request_enable, "LE Connection CTE Request Enable")
#endif
#if (APP_LE_AOA_AOD_EN && APP_LE_CTE_RESPONSE_EN)
    HCI_CMD_ENTRY(HCI_OGF_LE_CONTROLLER, HCI_CMD_LE_CONNECTION_RESPONSE_ENABLE, hci_cmd_handle_le_connection_response_enable, "LE Connection CTE Response Enable")
#endif
    HCI_CMD_ENTRY(HCI_OGF_LE_CONTROLLER, HCI_CMD_LE_READ_ANTENNA_INFORMATION, hci_cmd_handle_le_read_antenna_information, "LE Read Antenna Information")
#endif
#if APP_LE_PERIODIC_ADV_SYNC_EN
    HCI_CMD_ENTRY(HCI_OGF_LE_CONTROLLER, HCI_CMD_LE_SET_PERIODIC_ADVERTISING_RECEIVE_ENABLE, hci_cmd_handle_empty, "LE Set Periodic Advertising Receive Enable")
#endif
#if APP_LE_PAST_EN
    HCI_CMD_ENTRY(HCI_OGF_LE_CONTROLLER, HCI_CMD_LE_PERIODIC_ADVERTISING_SYNC_TRANSFOR, hci_cmd_handle_empty, "LE Periodic Advertising Sync Transfer")
    HCI_CMD_ENTRY(HCI_OGF_LE_CONTROLLER, HCI_CMD_LE_PERIODIC_ADVERTISING_SET_INFO_TRANSFOR, hci_cmd_handle_empty, "LE Periodic Advertising Set Info Transfer")
    HCI_CMD_ENTRY(HCI_OGF_LE_CONTROLLER, HCI_CMD_LE_SET_PERIODIC_ADV_SYNC_TRANSFOR_PARAMETERS, hci_cmd_handle_empty, "LE Set Periodic Advertising Sync Transfer Parameters")
    HCI_CMD_ENTRY(HCI_OGF_LE_CONTROLLER, HCI_CMD_LE_SET_DEFAULT_PERIODIC_ADV_SYNC_TRANSFOR_PARAMS, hci_cmd_handle_empty, "LE Set Default Periodic Advertising Sync Transfer Parameters")
#endif
    HCI_CMD_ENTRY(HCI_OGF_LE_CONTROLLER, HCI_CMD_LE_GENERATE_DHKEY_V2, hci_cmd_handle_empty, "LE Generate DHKey V2")
    HCI_CMD_ENTRY(HCI_OGF_LE_CONTROLLER, HCI_CMD_LE_MODIFY_SLEEP_CLOCK_ACCURACY, hci_cmd_handle_empty, "LE Modify Sleep Clock Accuracy")
    HCI_CMD_ENTRY(HCI_OGF_LE_CONTROLLER, HCI_CMD_LE_REQUEST_PEER_SCA, hci_cmd_handle_empty, "LE Request Peer SCA")
    HCI_CMD_ENTRY(HCI_OGF_LE_CONTROLLER, HCI_CMD_LE_REMOVE_ISO_DARA_PATH, hci_cmd_handle_empty, "LE Remove ISO Data Path")
    HCI_CMD_ENTRY(HCI_OGF_LE_CONTROLLER, HCI_CMD_LE_SET_HOST_FEATURE, hci_cmd_handle_le_set_host_feature, "LE Set Host Feature")
    HCI_CMD_ENTRY(HCI_OGF_LE_CONTROLLER, HCI_CMD_LE_READ_ISO_LINK_QUALITY, hci_cmd_handle_empty, "LE Read ISO Link Quality")
    HCI_CMD_ENTRY(HCI_OGF_LE_CONTROLLER, HCI_CMD_LE_ENHANCED_READ_TRANSMIT_POWER_LEVEL, hci_cmd_handle_empty, "LE Enhanced Read Transmit Power Level")
    HCI_CMD_ENTRY(HCI_OGF_LE_CONTROLLER, HCI_CMD_LE_READ_REMOTE_TRANSMIT_POWER_LEVEL, hci_cmd_handle_empty, "LE Read Remote Transmit Power Level")
    HCI_CMD_ENTRY(HCI_OGF_LE_CONTROLLER, HCI_CMD_LE_SET_PATH_LOSS_REPORTING_PARAMETERS, hci_cmd_handle_empty, "LE Set Path Loss Reporting Parameters")
    HCI_CMD_ENTRY(HCI_OGF_LE_CONTROLLER, HCI_CMD_LE_SET_PATH_LOSS_REPORTING_ENABLE, hci_cmd_handle_empty, "LE Set Path Loss Reporting Enable")
    HCI_CMD_ENTRY(HCI_OGF_LE_CONTROLLER, HCI_CMD_LE_SET_TRANSMIT_POWER_REPORTING_ENABLE, hci_cmd_handle_empty, "LE Set Transmit Power Reporting Enable")
#if (APP_BQB_TEST_EN && APP_LE_PRIVACY_EN && APP_LE_RPA_ADV_DATA_RELATED_ADDRESS_CHANGE_EN)
    HCI_CMD_ENTRY(HCI_OGF_LE_CONTROLLER, HCI_CMD_LE_SET_DATA_RELATE_ADDRESS_CHANGES, hci_cmd_handle_le_set_data_relate_address_changes, "LE Set Data Related Address Changes")
#endif
};


const hci_ocf_cmd_t hci_vendor_ocf_table[] = {
    HCI_CMD_ENTRY(HCI_OGF_VENDOR, HCI_TELINK_READ_REG, hci_cmd_handle_telink_read_reg, "Telink Read Register")
    HCI_CMD_ENTRY(HCI_OGF_VENDOR, HCI_TELINK_WRITE_REG, hci_cmd_handle_telink_write_reg, "Telink Write Register")
    HCI_CMD_ENTRY(HCI_OGF_VENDOR, HCI_TELINK_SET_TX_PWR, hci_cmd_handle_telink_set_tx_pwr, "Telink Set Tx Power")
    HCI_CMD_ENTRY(HCI_OGF_VENDOR, HCI_TELINK_REBOOT_MCU, hci_cmd_handle_telink_reboot_mcu, "Telink Reboot MCU")
    HCI_CMD_ENTRY(HCI_OGF_VENDOR, HCI_TELINK_SET_RXTX_DATA_LEN, hci_cmd_handle_empty, "Telink Set RxTx Data Length")
};


#undef HCI_CMD_ENTRY

//////////////////////////////////////////////////////////////////////////////////
//  OGF top-level table (sorted by OGF ascending)
//////////////////////////////////////////////////////////////////////////////////
const hci_ogf_group_t hci_ogf_table[] = {
    { HCI_OGF_LINK_CONTROL,        hci_link_ctrl_ocf_table, sizeof(hci_link_ctrl_ocf_table)/sizeof(hci_link_ctrl_ocf_table[0]) },
    { HCI_OGF_CONTROLLER_BASEBAND, hci_cbc_ocf_table,       sizeof(hci_cbc_ocf_table)/sizeof(hci_cbc_ocf_table[0]) },
    { HCI_OGF_INFORMATIONAL,       hci_ip_ocf_table,        sizeof(hci_ip_ocf_table)/sizeof(hci_ip_ocf_table[0]) },
    { HCI_OGF_STATUS_PARAMETERS,   hci_sp_ocf_table,        sizeof(hci_sp_ocf_table)/sizeof(hci_sp_ocf_table[0]) },
    { HCI_OGF_LE_CONTROLLER,       hci_le_ocf_table,        sizeof(hci_le_ocf_table)/sizeof(hci_le_ocf_table[0]) },
    { HCI_OGF_VENDOR,              hci_vendor_ocf_table,    sizeof(hci_vendor_ocf_table)/sizeof(hci_vendor_ocf_table[0]) },
};


//////////////////////////////////////////////////////////////////////////////////
//  runtime switch for HCI command log, works together with HCI_CMD_LOG_EN
//////////////////////////////////////////////////////////////////////////////////
u8 hci_cmd_log_en = 0;

void blc_hci_setCmdLogEnable(u8 en)
{
    hci_cmd_log_en = en ? 1 : 0;
}


void blc_hci_register_user_handler(void *usrHandler)
{
    blc_hci_user_handler = usrHandler;
}


 /**
 *  @brief      Table-driven HCI packet entry, replaces the old blc_hci_handler.
 *  @param[in]  *p - the pointer of HCI data
 *  @param[in]  n  - the length of HCI data
 *  @return     0
 */
int blc_hci_dispatch (u8 *p, int n)
{
    u8 para[72] = {0};

    /* user handler call-back */
    if (blc_hci_user_handler)
    {
        if (blc_hci_user_handler(p,n))
        {
            return 0;
        }
    }

    //////////////////////////////////////////////////////////////////////////////////
    //  Table-driven dispatch entry (replaces blc_hci_handler)
    //  1. parse OGF from opcode and search the OGF top-level table
    //  2. linear search the OCF sub-table for the full opcode
    //  3. hit:    trace -> unified log -> invoke handler
    //  4. miss:   log unknown command -> reply "Unknown HCI Command" error event
    //             (hci_cmdStatus_evt with a ble_sts_t error code)
    //////////////////////////////////////////////////////////////////////////////////

    //      BLE module command, see in module folder spp
    ////////////    ACL_data/L2CAP pay load: p[1] handle; p[2]: flag; p[4:3] length //
    if (p[0] == HCI_TYPE_ACL_DATA)  //(p[2] & 0x30) == 1: continuous data; 0: first data
    {
        //Push Host ACL data to Controller
        //Handle:12|PB flag:2|BC flag:2 (2B)|Data Total Length(2B)  *pData
        blc_hci_receiveHostACLData( p[1] + (p[2]&15) * 256, (p[2]&0x30)>>4, (p[2]&0xc0)>>6, p+3);

    #if (!HCI_NEW_FIFO_FEATURE_ENABLE) /* Num of complete process in above FUNC: blc_hci_receiveHostACLData */
        para[0] = 1;
        para[1] = p[1];
        para[2] = p[2] & 15;
        para[3] = 1;
        para[4] = 0;
        blc_hci_send_event (HCI_FLAG_EVENT_BT_STD | HCI_EVT_NUM_OF_COMPLETE_PACKETS, para, 5);
    #endif

        return 1;
    }
    ////////////   host command ////////////////////////////////
    else if (p[0] == HCI_TYPE_CMD)
    {
        u16 opcode = p[1] | (p[2] << 8);
        const u8 *p_param = p + 4;  //p_param points to the first parameter byte
        const hci_ogf_group_t *p_group = NULL;
        const hci_ocf_cmd_t *p_entry = NULL;
        u8 i;

        // 1. search the OGF top-level table
        for (i = 0; i < (u8)(sizeof(hci_ogf_table)/sizeof(hci_ogf_table[0])); i++)
        {
            if (hci_ogf_table[i].ogf == (u8)((opcode >> 10) & 0x3F))
            {
                p_group = &hci_ogf_table[i];
                break;
            }
        }

        // 2. search the OCF sub-table of the matched OGF group
        if (p_group)
        {
            for (i = 0; i < p_group->entry_cnt; i++)
            {
                if (p_group->ocf_sub_table[i].opcode == opcode)
                {
                    p_entry = &p_group->ocf_sub_table[i];
                    break;
                }
            }
        }

        if (p_entry)
        {
        #if HCI_CMD_LOG_EN
            // unified command log: opcode, command name and parameters
            if (hci_cmd_log_en)
            {
                tlkapi_printf(1, "[HCI][CMD] opcode 0x%04X %s, para len %d\n", opcode, p_entry->cmd_name, p[3]);
                tlkapi_send_string_data(1, "[HCI][CMD] params", p + 4, p[3]);
            }
        #endif

            // 3. invoke the handler; the handler replies its own event
            hci_cmd_evt_pending = 1;
            p_entry->handler(opcode, p_param);

            // 4. if the handler did not reply (empty handler / module disabled /
            //    parameters not checked), the dispatch framework replies the
            //    unified error event with a ble_sts_t error code
            if (hci_cmd_evt_pending)
            {
                hci_cmd_evt_pending = 0;
                hci_cmdStatus_evt(1, opcode & 0xFF, (opcode >> 8) & 0xFF, (u8)HCI_ERR_UNKNOWN_HCI_CMD, para);
                blc_hci_send_event (HCI_FLAG_EVENT_BT_STD | HCI_EVT_CMD_STATUS, para, 4);
            }
        }
        else
        {
        #if HCI_CMD_LOG_EN
            if (hci_cmd_log_en)
            {
                tlkapi_printf(1, "[HCI][CMD] unknown opcode 0x%04X\n", opcode);
            }
        #endif

            // unknown OGF / unknown OCF: reply "Unknown HCI Command" error event
            hci_cmdStatus_evt(1, opcode & 0xFF, (opcode >> 8) & 0xFF, (u8)HCI_ERR_UNKNOWN_HCI_CMD, para);
            blc_hci_send_event (HCI_FLAG_EVENT_BT_STD | HCI_EVT_CMD_STATUS, para, 4);
        }
    }
    return 0;
}

int blc_hci_getFreeTxFIFONum(void)
{

    u8 fifo_usedNum = (bltHci_txfifo.wptr - bltHci_txfifo.rptr) & 255;

    if (bltHci_txfifo.num)
    {
        return bltHci_txfifo.num - fifo_usedNum;
    }

    return 0;
}

int blc_hci_isHciTxFIFOfull(void)
{

    if (((bltHci_txfifo.wptr - bltHci_txfifo.rptr) & 255) < bltHci_txfifo.num)
    {
        return 0;  //there still are buffer to use.
    }

    return -1;
}

//// l2cap pb flag type
#define APP_HCI_L2CAP_CONTINUING_PKT 0x01
///////////////////////////////////////////
// TX
///////////////////////////////////////////
#if HCI_SEND_NUM_OF_CMP_AFT_ACK
_attribute_ram_code_
#endif
int blc_hci_send_data (u32 h, u8 *para, int n)
{
    u8 *p = NULL;
    if (((bltHci_txfifo.wptr - bltHci_txfifo.rptr) & 255) < bltHci_txfifo.num)
    {
        p = bltHci_txfifo.p + (bltHci_txfifo.wptr & bltHci_txfifo.mask) * bltHci_txfifo.size;
    }

    if (!p || n >= bltHci_txfifo.size)
    {
        #if (UPPER_TESTER_HCI_LOG_EN)
        if (h & HCI_FLAG_EVENT_BT_STD)
        {
            tlkapi_send_string_data(UPPER_TESTER_HCI_LOG_EN, "controller TX FIFO overflow", 0, 0);
        }
        #endif

        return -1;
    }

    int nl = n + 4;
    if (h & HCI_FLAG_EVENT_TLK_MODULE)
    {
        *p++ = nl;
        *p++ = nl >> 8;
        *p++ = 0xff;
        *p++ = n + 2;
        *p++ = h;
        *p++ = h>>8;
        smemcpy (p, para, n);
        p += n;
    }
    else if (h & HCI_FLAG_EVENT_BT_STD)
    {
        //skip le adv active evt
        if ( (h&0xff) == HCI_EVT_LE_META && \
        (para[0] == HCI_SUB_EVT_LE_ADVERTISING_REPORT ||para[0] == HCI_SUB_EVT_LE_EXTENDED_ADVERTISING_REPORT))
        {
            p = NULL;
            if (((bltHci_txfifo.wptr - bltHci_txfifo.rptr) & 255) < bltHci_txfifo.num- HCI_ADV_REPORT_EVT_RSVD_FIFO)  //keep 3 fifo left for others evt
            {
                p = bltHci_txfifo.p + (bltHci_txfifo.wptr & bltHci_txfifo.mask) * bltHci_txfifo.size;
            }
            if (!p)
            {
                return -1;
            }
        }

    #if HCI_TX_FIFO_OPTIMIZE_EN
        if (!(para[0] == HCI_SUB_EVT_LE_ADVERTISING_REPORT || para[0] == HCI_SUB_EVT_LE_EXTENDED_ADVERTISING_REPORT))
        {
            u8 w = bltHci_txfifo.wptr - 1;

            if ((u8)(bltHci_txfifo.wptr - bltHci_txfifo.rptr) >= 3)
            {
                while (w != bltHci_txfifo.rptr)  //H5 slide win = 1
                {
                    u8 *pBuf = bltHci_txfifo.p + (w & bltHci_txfifo.mask) * bltHci_txfifo.size;
                    if (pBuf[2] == HCI_TYPE_ACL_DATA ||
                    (pBuf[2] == HCI_TYPE_EVENT && (pBuf[3] != 0x3E || (pBuf[3] == 0x3E && pBuf[5] != 0x02 && pBuf[5] != 0x0D) )))
                    {
                        break;
                    }
                    w--;
                }

                if (w != (u8)(bltHci_txfifo.wptr-1))
                {
                    w++;
                    p = bltHci_txfifo.p + (w & bltHci_txfifo.mask) * bltHci_txfifo.size;

                    *p++ = n + 3;  //3: 1(HCI Type) + 1(Event Code) + 1(Parameter Total Length)
                    *p++ = 0x0;
                    *p++ = HCI_TYPE_EVENT;  //HCI Type
                    *p++ = h;  //Event Code
                    *p++ = n;  //Parameter Total Length
                    smemcpy (p, para, n);
                    p += n;

                    return 0;  //[!!!important]
                }
            }
        }
    #endif

        *p++ = n + 3;  //3: 1(HCI Type) + 1(Event Code) + 1(Parameter Total Length)
        *p++ = (n+3)>>8;
        *p++ = HCI_TYPE_EVENT;  //HCI Type
        *p++ = h;  //Event Code
        *p++ = n;  //Parameter Total Length
        smemcpy (p, para, n);
        p += n;
    }
    else if (h & HCI_FLAG_ACL_BT_STD)  //ACL data
    {
    #if HCI_TX_FIFO_OPTIMIZE_EN
        p = NULL;
        if (((bltHci_txfifo.wptr - bltHci_txfifo.rptr) & 255) < bltHci_txfifo.num - 2)  //keep 2 fifo left for others evt
        {
            p = bltHci_txfifo.p + (bltHci_txfifo.wptr & bltHci_txfifo.mask) * bltHci_txfifo.size;
        }
        if (!p)
        {
            return -1;
        }

        u8 w = bltHci_txfifo.wptr - 1;

        if ((u8)(bltHci_txfifo.wptr - bltHci_txfifo.rptr) >= bltHci_txfifo.num - 8)
        {
            while (w != bltHci_txfifo.rptr)  //H5 slide win = 1
            {
                u8 *pBuf = bltHci_txfifo.p + (w & bltHci_txfifo.mask) * bltHci_txfifo.size;
                if (pBuf[2] == HCI_TYPE_ACL_DATA ||
                (pBuf[2] == HCI_TYPE_EVENT && (pBuf[3] != 0x3E || (pBuf[3] == 0x3E && pBuf[5] != 0x02 && pBuf[5] != 0x0D) )))
                {
                    break;
                }
                w--;
            }

            if (w != (u8)(bltHci_txfifo.wptr-1))
            {
                w++;
                p = bltHci_txfifo.p + (w & bltHci_txfifo.mask) * bltHci_txfifo.size;

                n = para[1];  // para[1]: rf_len
                *p++ = n + 5;  // handle| PB | BC :2byte    data total length: 2byte  : ACL date Type(0x02) 1byte
                *p++ = (n + 5) >> 8;
                *p++ = 0x02;
                *p++ = h;  // para[1]: llid        //Handle:12|PB flag:2|BC flag:2 (2B)
                *p++ = ((h>>8)&0x0F) | ((para[0]&3) == APP_HCI_L2CAP_CONTINUING_PKT ? 0x10 : 0x20);  //start llid 2 ->0x20 ;  continue llid 1 ->0x10
                *p++ = n;  //HCI ACL Data Total Length (2B)
                *p++ = n >> 8;
                smemcpy (p, para + 2, n);
                p += n;
            #if APP_HCI_FLOW_CTRL_EN
                hci_reduceOneHostAvailBuf();
            #endif
                return 0;  //[!!!important]
            }
        }
    #endif
        n = para[1];  // para[1]: rf_len
        *p++ = n + 5;  // handle| PB | BC :2byte    data total length: 2byte  : ACL date Type(0x02) 1byte
        *p++ = (n + 5) >> 8;
        *p++ = 0x02;
        *p++ = h;  // para[1]: llid        //Handle:12|PB flag:2|BC flag:2 (2B)
        *p++ = ((h>>8)&0x0F) | ((para[0]&3) == APP_HCI_L2CAP_CONTINUING_PKT ? 0x10 : 0x20);  //start llid 2 ->0x20 ;  continue llid 1 ->0x10
        *p++ = n;  //HCI ACL Data Total Length (2B)
        *p++ = n >> 8;
        smemcpy (p, para + 2, n);
        p += n;
    }
    else if (h & HCI_FLAG_EVENT_PHYTEST_2_WIRE_UART)
    {
        *p++ = n;  //length
        *p++ = n >> 8;
        smemcpy (p, para, n);
    }

    bltHci_txfifo.wptr++;

    return 0;
}
