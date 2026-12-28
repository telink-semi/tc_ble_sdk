# V4.0.2.6(PR)

### Version

* SDK version: tc_ble_sdk_V4.0.2.6
* Chip Version
    - B85: TLSR825X
    - B87: TLSR827X
    - TC321X (A0/A1/B0)
    - TC123X (A0/A1)
* Hardware Version
    - B85: C1T139A30_V1_2, C1T139A3_V2_0
    - B87: C1T197A30_V1_1, C1T201A3_V1_0
    - TC321X: C1T357A20_V1_1, C1T362A5_V1_0, C1T357A78_V1_0, C1T357A20_V2_1
    - TC123X: C1T414A20_V1_1, C1T415A20_V1_0
* Platform Version
    - tc_platform_sdk V3.7.0
* Toolchain Version
    - TC32 ELF GCC4.3
* IDE
    - [Telink IoT Studio](https://www.telink-semi.com/development-tools)
    - [Telink VS Code Extension](https://marketplace.visualstudio.com/items?itemName=Telink.tlk)

### Note

- (B85/B87/TC321X/TC123X): The reference designs call `pm_update_status_info` during initialization to update and record the wake-up/reset source of the device.

### Features

- **flash**
    * (TC321X/TC123X): Added support for new flash and implemented protection mechanisms for them.
- **ble**
    * (B85/B87/TC321X/TC123X): Added the APIs `blc_ll_disableGlobalInterrupt` and `blc_ll_enableGlobalInterrupt`, which can be used to disable the global interrupt during Flash operations and to enable it again afterwards with the BLE schedule rebuilt.
- **board**
    * (TC123X): Added support for the EVK board C1T415A20.

### Bug Fixes

- **advertising**
    - (B85/B87/TC321X/TC123X): Fixed an issue where a connecting device using an RPA (resolvable private address) could not establish a connection to a device that advertises with a directed advertisement based on its IDA (identity address):
        - Detailed description: For a directed advertisement, the advertiser validates the initiator address carried in the received connect request. When the local device advertised with its IDA while the peer initiated the connection with a RPA, the connect request was treated as not addressed to the local device, so the connection could not be established.
        - Fixing effect: The connection can be established normally in this case.
        - Update suggestion: Evaluate if needed.
    - (B85/B87/TC321X/TC123X): Fixed an issue where extended advertising behaved abnormally when a custom subset of advertising channels was configured:
        - Detailed description: When the application configured extended advertising to use a customized subset of the advertising channels, an out-of-bounds array access occurred, which caused abnormal advertising behavior.
        - Fixing effect: Extended advertising works normally with any customized advertising channel setting.
        - Update suggestion: Evaluate if needed.
- **connection**
    - (TC321X/TC123X): Fixed an issue where the connection could be disconnected when the application disables interrupts frequently:
        - Detailed description: When the application frequently disables and enables interrupts (for example to access the Flash), the RF transmit timestamp could be abnormal and the link was disconnected.
        - Fixing effect: The connection remains stable when the application frequently disables and enables interrupts.
        - Update suggestion: Evaluate if needed.
- **print**
    - (TC123X): Fixed an issue where the debug log output through the emulated UART was incorrect:
        - Detailed description: The clock source used by the emulated UART does not exist on TC123X, so the baud rate of the log output was incorrect.
        - Fixing effect: The debug log is output correctly.
        - Update suggestion: Evaluate if needed.

### Refactoring

- **hci**
    - (B85/B87/TC321X/TC123X): The HCI command dispatch logic is moved from the stack layer to the application layer, using table-driven command dispatch, and the command table and custom commands can be trimmed through the `APP_LE_*` macros.
    - (B85/B87/TC321X/TC123X): The HCI transport layer has been cleaned up and optimized to reduce the RAM usage.
- **profile**
    - (B85/B87/TC321X/TC123X): Removed the unused profile storage module and the client-only dead code.
- **application**
    - (B85/B87/TC321X/TC123X): Removed the `CONN_MAX_NUM_CONFIG` macro from the reference designs configurations; the connection number is configured by `ACL_CENTRAL_MAX_NUM` and `ACL_PERIPHR_MAX_NUM`.
    - (TC123X): Adapted the reference designs to TC123X, including the HCI/UART configuration of the `ble_controller` and `feature_test` demos and the default EVK board selection.

### BREAKING CHANGES

- (TC321X/TC123X): The retention data is split into `.retention_data` and `.retention_bss`; if the link file (`boot.link`) or the startup file is customized in your project, please update it according to the latest SDK.

### Optimization

- (TC321X/TC123X): Optimized power consumption in BLE advertising and connection states, reducing the average operating current and extending the battery life of battery-powered products.
- (TC321X/TC123X): Optimized the retention data layout, reducing the firmware size.

### Known issues
- N/A

### CodeSize

* **B85**

| reference design    | Firmware size (kBytes) | SRAM size (kBytes) | deepsleep retention SRAM size (kBytes) |
| :------------------ | :--------------------: | :----------------: | :------------------------------------: |
| acl_peripheral_demo |          85.7          |        33.7        |                  30.2                  |
| acl_central_demo    |          72.6          |        37.8        |                   /                    |
| acl_connection_demo |          91.2          |        45.3        |                   /                    |
| acl_c1p1_demo       |          97.5          |        35.8        |                  31.5                  |


* **B87**

| reference design    | Firmware size (kBytes) | SRAM size (kBytes) | deepsleep retention SRAM size (kBytes) |
| :------------------ | :--------------------: | :----------------: | :------------------------------------: |
| acl_peripheral_demo |          85.0          |        33.5        |                  30.0                  |
| acl_central_demo    |          72.8          |        37.5        |                   /                    |
| acl_connection_demo |          91.9          |        44.8        |                   /                    |
| acl_c1p1_demo       |          96.6          |        35.6        |                  31.3                  |


* **TC321X**

| reference design    | Firmware size (kBytes) | SRAM size (kBytes) | deepsleep retention SRAM size (kBytes) |
| :------------------ | :--------------------: | :----------------: | :------------------------------------: |
| acl_peripheral_demo |          85.3          |        37.0        |                  35.9                  |
| acl_central_demo    |          81.4          |        41.6        |                   /                    |
| acl_connection_demo |          99.9          |        48.9        |                   /                    |
| acl_c1p1_demo       |         101.3          |        39.1        |                  37.5                  |
| ble_remote          |         103.3          |        43.6        |                  40.9                  |
| eslp_esl_demo       |         163.8          |        55.6        |                  49.4                  |


- **TC123X**

| reference design    | Firmware size (kBytes) | SRAM size (kBytes) | deepsleep retention SRAM size (kBytes) |
| :------------------ | :--------------------: | :----------------: | :------------------------------------: |
| acl_peripheral_demo |          80.4          |        37.3        |                  36.2                  |
| acl_central_demo    |          74.8          |        42.1        |                   /                    |
| acl_connection_demo |          93.8          |        49.4        |                   /                    |
| acl_c1p1_demo       |          95.3          |        39.4        |                  37.7                  |

### Version

* SDK 版本: tc_ble_sdk_V4.0.2.6
* Chip 版本
    - B85: TLSR825X
    - B87: TLSR827X
    - TC321X (A0/A1/B0)
    - TC123X (A0/A1)
* Hardware 版本
    - B85: C1T139A30_V1_2, C1T139A3_V2_0
    - B87: C1T197A30_V1_1, C1T201A3_V1_0
    - TC321X: C1T357A20_V1_1, C1T362A5_V1_0, C1T357A78_V1_0, C1T357A20_V2_1
    - TC123X: C1T414A20_V1_1, C1T415A20_V1_0
* Platform 版本
    - tc_platform_sdk V3.7.0
* Toolchain 版本
    - TC32 ELF GCC4.3
* IDE
    - [Telink IoT Studio](https://www.telink-semi.com/development-tools)
    - [Telink VS Code Extension](https://marketplace.visualstudio.com/items?itemName=Telink.tlk)

### Note

  - (B85/B87/TC321X/TC123X)：参考设计在初始化时调用 pm_update_status_info 接口，用于更新并记录设备的唤醒/复位来源。

### Features

* **flash**
    * (TC321X/TC123X)：新增 flash 并为其添加保护处理。
* **ble**
    * (B85/B87/TC321X/TC123X)：新增接口 blc_ll_disableGlobalInterrupt 和 blc_ll_enableGlobalInterrupt，用于在 Flash 操作期间关闭全局中断，以及操作结束后重新打开全局中断并重建 BLE 调度。
* **board**
    * (TC123X)：新增 EVK 板 C1T415A20 支持。

### Bug Fixes

- **advertising**
    - (B85/B87/TC321X/TC123X)：修复了发起方使用RPA(可解析私有地址)时，无法与使用IDA(身份地址)发送定向广播的设备建立连接的问题：
        - 详细描述：设备处理定向广播时会校验收到的连接请求中的发起方地址。当本地设备使用IDA发送定向广播、对端使用RPA发起连接时，该连接请求被判定为不是发给本设备的，导致连接无法建立。
        - 修复效果：该场景下可以正常建立连接。
        - 更新建议：自行评估。
    - (B85/B87/TC321X/TC123X)：修复了配置自定义广播信道子集时扩展广播行为异常的问题：
        - 详细描述：应用为扩展广播配置自定义的广播信道子集时，存在数组越界访问，导致广播行为异常。
        - 修复效果：任意自定义广播信道配置下扩展广播均正常工作。
        - 更新建议：自行评估。
- **connection**
    - (TC321X/TC123X)：修复了应用频繁关闭中断时连接可能断开的问题：
        - 详细描述：应用频繁关闭、打开中断（例如访问 Flash）时，射频发送时间戳可能异常，导致连接断开。
        - 修复效果：应用频繁关闭、打开中断时连接保持稳定。
        - 更新建议：自行评估。
- **print**
    - (TC123X)：修复了模拟串口打印的调试信息错误的问题：
        - 详细描述：模拟串口打印使用的时钟源在 TC123X 上不存在，导致打印的波特率错误。
        - 修复效果：调试信息可以正常打印。
        - 更新建议：自行评估。

### Refactoring

* **hci**
    * (B85/B87/TC321X/TC123X)：HCI 命令解析逻辑由协议栈层上移到应用层，采用表驱动命令解析，支持通过 APP_LE_* 宏裁剪命令表及自定义命令。
    * (B85/B87/TC321X/TC123X)：HCI 传输层清理冗余代码，优化实现，降低 RAM 占用。
* **profile**
    * (B85/B87/TC321X/TC123X)：删除未使用的 profile storage 模块以及 client 侧无用代码。
* **application**
    * (B85/B87/TC321X/TC123X)：删除参考设计配置中的 CONN_MAX_NUM_CONFIG 宏，连接数由 ACL_CENTRAL_MAX_NUM 和 ACL_PERIPHR_MAX_NUM 配置。
    * (TC123X)：参考设计适配 TC123X，包括 ble_controller 和 feature_test demo 的 HCI/UART 配置以及默认 EVK 板选择。

### BREAKING CHANGES

* (TC321X/TC123X)：retention 数据拆分为 .retention_data 和 .retention_bss 两个段；如果工程中自定义了 link 文件（boot.link）或启动文件，需要按最新 SDK 同步更新。

### Optimization

- (TC321X/TC123X)：优化了 BLE 广播态和连接态的功耗，降低了平均工作电流，延长了电池供电产品的续航时间。
- (TC321X/TC123X)：优化了 retention 数据布局，减小了固件体积。

### Known issues
- N/A

### CodeSize

* **B85**

| reference design    | Firmware size (kBytes) | SRAM size (kBytes) | deepsleep retention SRAM size (kBytes) |
| :------------------ | :--------------------: | :----------------: | :------------------------------------: |
| acl_peripheral_demo |          85.7          |        33.7        |                  30.2                  |
| acl_central_demo    |          72.6          |        37.8        |                   /                    |
| acl_connection_demo |          91.2          |        45.3        |                   /                    |
| acl_c1p1_demo       |          97.5          |        35.8        |                  31.5                  |


* **B87**

| reference design    | Firmware size (kBytes) | SRAM size (kBytes) | deepsleep retention SRAM size (kBytes) |
| :------------------ | :--------------------: | :----------------: | :------------------------------------: |
| acl_peripheral_demo |          85.0          |        33.5        |                  30.0                  |
| acl_central_demo    |          72.8          |        37.5        |                   /                    |
| acl_connection_demo |          91.9          |        44.8        |                   /                    |
| acl_c1p1_demo       |          96.6          |        35.6        |                  31.3                  |


* **TC321X**

| reference design    | Firmware size (kBytes) | SRAM size (kBytes) | deepsleep retention SRAM size (kBytes) |
| :------------------ | :--------------------: | :----------------: | :------------------------------------: |
| acl_peripheral_demo |          85.3          |        37.0        |                  35.9                  |
| acl_central_demo    |          81.4          |        41.6        |                   /                    |
| acl_connection_demo |          99.9          |        48.9        |                   /                    |
| acl_c1p1_demo       |         101.3          |        39.1        |                  37.5                  |
| ble_remote          |         103.3          |        43.6        |                  40.9                  |
| eslp_esl_demo       |         163.8          |        55.6        |                  49.4                  |


- **TC123X**

| reference design    | Firmware size (kBytes) | SRAM size (kBytes) | deepsleep retention SRAM size (kBytes) |
| :------------------ | :--------------------: | :----------------: | :------------------------------------: |
| acl_peripheral_demo |          80.4          |        37.3        |                  36.2                  |
| acl_central_demo    |          74.8          |        42.1        |                   /                    |
| acl_connection_demo |          93.8          |        49.4        |                   /                    |
| acl_c1p1_demo       |          95.3          |        39.4        |                  37.7                  |

# V4.0.2.5(PR)

### Version

* SDK version: tc_ble_sdk_V4.0.2.5
* Chip Version
    - B85: TLSR825X
    - B87: TLSR827X
    - TC321X (A0/A1/B0)
    - TC123X (A0)
* Hardware Version
    - B85: C1T139A30_V1_2, C1T139A3_V2_0
    - B87: C1T197A30_V1_1, C1T201A3_V1_0
    - TC321X: C1T357A20_V1_1, C1T362A5_V1_0, C1T357A78_V1_0, C1T357A20_V2_1
    - TC123X: C1T414A20_V1_1
* Platform Version
    - tc_platform_sdk V3.5.2
* Toolchain Version
    - TC32 ELF GCC4.3 ( IDE: [Telink IoT Studio](https://www.telink-semi.com/development-tools) )

### Note

- N/A

### Features

- **calibration**
    * (TC123X): Add logic to read calibration values and IEEE address from the 256KB Flash.


### Bug Fixes

- **watchdog**
    - (TC123X): Fixed an issue where the 32k watchdog reset time could be shorter than the configured interval due to hardware inaccuracies:
        - Detailed description: To ensure that the watchdog reset time never falls below the set interval, software compensation has been introduced by adding a maximum allowable timing error as an offset during interval configuration.  
        - Fixing effect: The 32k watchdog reset time will never be less than the configured interval. 
        - Update suggestion: Using the watchdog must be updated.



### Refactoring

- **pm**
    - (TC321X): The `pm_set_power_mode` interface is not publicly available, removed the interface declaration.
- **rf**
    - (TC321X): Optimize RF‑related configurations to improve communication stability.


### BREAKING CHANGES

* N/A

### CodeSize

* **B85**

| reference design    | Firmware size (kBytes) | SRAM size (kBytes) | deepsleep retention SRAM size (kBytes) |
| :------------------ | :--------------------: | :----------------: | :------------------------------------: |
| acl_peripheral_demo |          83.5          |        32.5        |                  28.9                  |
| acl_central_demo    |          74.1          |        37.3        |                   /                    |
| acl_connection_demo |          89.2          |        43.6        |                   /                    |
| acl_c1p1_demo       |          95.4          |        34.3        |                  30.3                  |


* **B87**

| reference design    | Firmware size (kBytes) | SRAM size (kBytes) | deepsleep retention SRAM size (kBytes) |
| :------------------ | :--------------------: | :----------------: | :------------------------------------: |
| acl_peripheral_demo |          82.9          |         32         |                  28.5                  |
| acl_central_demo    |          75.3          |        37.5        |                   /                    |
| acl_connection_demo |          91.6          |        44.6        |                   /                    |
| acl_c1p1_demo       |          96.3          |        35.3        |                  31.2                  |


* **TC321X**

| reference design    | Firmware size (kBytes) | SRAM size (kBytes) | deepsleep retention SRAM size (kBytes) |
| :------------------ | :--------------------: | :----------------: | :------------------------------------: |
| acl_peripheral_demo |          91.6          |        34.6        |                  31.3                  |
| acl_central_demo    |          84.5          |        41.1        |                   /                    |
| acl_connection_demo |         100.3          |        47.6        |                   /                    |
| acl_c1p1_demo       |         105.1          |        37.9        |                  33.9                  |
| ble_remote          |         107.2          |        42.4        |                  37.5                  |
| eslp_esl_demo       |         162.6          |        49.2        |                  45.4                  |

- **TC123X**

| reference design    | Firmware size (kBytes) | SRAM size (kBytes) | deepsleep retention SRAM size (kBytes) |
| :------------------ | :--------------------: | :----------------: | :------------------------------------: |
| acl_peripheral_demo |          82.5          |        33.6        |                  30.3                  |
| acl_central_demo    |          75.4          |        40.1        |                   /                    |
| acl_connection_demo |          90.9          |        46.4        |                   /                    |
| acl_c1p1_demo       |          96.0          |        37.0        |                  32.9                  |

### Version

* SDK 版本: tc_ble_sdk_V4.0.2.5
* Chip 版本
    - B85: TLSR825X
    - B87: TLSR827X
    - TC321X (A0/A1/B0)
    - TC123X (A0)
* Hardware 版本
    - B85: C1T139A30_V1_2, C1T139A3_V2_0
    - B87: C1T197A30_V1_1, C1T201A3_V1_0
    - TC321X: C1T357A20_V1_1, C1T362A5_V1_0, C1T357A78_V1_0, C1T357A20_V2_1
    - TC123X: C1T414A20_V1_1
* Platform 版本
    - tc_platform_sdk V3.5.2
* Toolchain 版本
    - TC32 ELF GCC4.3 ( IDE: [Telink IoT Studio](https://www.telink-semi.com/development-tools) )

### Note

  - N/A

### Features

* **calibration**
    * (TC123X)：增加从 256K 容量的 flash 中读取校准值和 ieee 地址值的逻辑。

### Bug Fixes

- **watchdog**
    - (TC123X)：修复了 32k watchdog 因硬件误差导致复位时间可能小于设置时间的问题：
        - 详细描述：为了保证在设置 interval 时，watchdog 的复位时间不会小于设置时间，在设置 interval 时，软件上增加了最大的时间误差，作为补偿值。
        - 修复效果：32k watchdog 复位时间永远不会小于设置时间。
        - 更新建议：使用 watchdog 必须更新。


### Refactoring

* **pm**
    * (TC321X)：pm_set_power_mode 接口不对外开放，删掉接口声明。
* **rf**
    * (TC321X)：优化RF相关配置，提高通信稳定性。

### BREAKING CHANGES

* N/A

### CodeSize

* **B85**

| reference design    | Firmware size (kBytes) | SRAM size (kBytes) | deepsleep retention SRAM size (kBytes) |
| :------------------ | :--------------------: | :----------------: | :------------------------------------: |
| acl_peripheral_demo |          83.5          |        32.5        |                  28.9                  |
| acl_central_demo    |          74.1          |        37.3        |                   /                    |
| acl_connection_demo |          89.2          |        43.6        |                   /                    |
| acl_c1p1_demo       |          95.4          |        34.3        |                  30.3                  |


* **B87**

| reference design    | Firmware size (kBytes) | SRAM size (kBytes) | deepsleep retention SRAM size (kBytes) |
| :------------------ | :--------------------: | :----------------: | :------------------------------------: |
| acl_peripheral_demo |          82.9          |         32         |                  28.5                  |
| acl_central_demo    |          75.3          |        37.5        |                   /                    |
| acl_connection_demo |          91.6          |        44.6        |                   /                    |
| acl_c1p1_demo       |          96.3          |        35.3        |                  31.2                  |


* **TC321X**

| reference design    | Firmware size (kBytes) | SRAM size (kBytes) | deepsleep retention SRAM size (kBytes) |
| :------------------ | :--------------------: | :----------------: | :------------------------------------: |
| acl_peripheral_demo |          91.6          |        34.6        |                  31.3                  |
| acl_central_demo    |          84.5          |        41.1        |                   /                    |
| acl_connection_demo |         100.3          |        47.6        |                   /                    |
| acl_c1p1_demo       |         105.1          |        37.9        |                  33.9                  |
| ble_remote          |         107.2          |        42.4        |                  37.5                  |
| eslp_esl_demo       |         162.6          |        49.2        |                  45.4                  |

- **TC123X**

| reference design    | Firmware size (kBytes) | SRAM size (kBytes) | deepsleep retention SRAM size (kBytes) |
| :------------------ | :--------------------: | :----------------: | :------------------------------------: |
| acl_peripheral_demo |          82.5          |        33.6        |                  30.3                  |
| acl_central_demo    |          75.4          |        40.1        |                   /                    |
| acl_connection_demo |          90.9          |        46.4        |                   /                    |
| acl_c1p1_demo       |          96.0          |        37.0        |                  32.9                  |





# V4.0.2.4(PR)

### Version

* SDK version: tc_ble_sdk_V4.0.2.4
* Chip Version
    - B85: TLSR825X
    - B87: TLSR827X
    - TC321X (A0/A1/B0)
    - TC123X (A0)
* Hardware Version
    - B85: C1T139A30_V1_2, C1T139A3_V2_0
    - B87: C1T197A30_V1_1, C1T201A3_V1_0
    - TC321X: C1T357A20_V1_1, C1T362A5_V1_0, C1T357A78_V1_0, C1T357A20_V2_1
    - TC123X: C1T414A20_V1_1
* Platform Version
    - tc_platform_sdk V3.5.0
* Toolchain Version
    - TC32 ELF GCC4.3 ( IDE: [Telink IoT Studio](https://www.telink-semi.com/development-tools) )

### Note

- N/A

### Features

- **Chip**
    - (TC123X): Supported chip TC123X A0.
- **STIMER**
    - (TC321X): Added interfaces stimer_get_lev_irq_status and stimer_clr_lev_irq_status for getting/clearing the stimer track 32k interrupt and the interrupt for completing the reading of the 32k tick value.


### Bug Fixes

- (TC321X): Fix the issue in gpio_set_interrupt_risc0/1/2/3 where other interrupts are mistakenly cleared.
    - Detailed description: Because |= retains all bits that have been set to 1 and writes them back, under the influence of the W1C (Write 1 to Clear) mechanism, this will cause the interrupt flag bits that are queuing up for processing to be mistakenly cleared.
    - After Fix: Fixed the issue of mistakenly clearing other interrupts.
    - Update Recommendation: When using RSIC IRQ, an update is necessary.


### Refactoring

- **ir**
    - (TC321X): Optimize the IR learning distance to improve the performance of infrared signal reception and enhance the reliability of remote control learning functionality.

### BREAKING CHANGES

* N/A.

### CodeSize

* **B85**

| reference design    | Firmware size (kBytes) | SRAM size (kBytes) | deepsleep retention SRAM size (kBytes) |
| :------------------ | :--------------------: | :----------------: | :------------------------------------: |
| acl_peripheral_demo |          83.5          |        32.5        |                  28.9                  |
| acl_central_demo    |          74.1          |        37.3        |                   /                    |
| acl_connection_demo |          89.2          |        43.6        |                   /                    |
| acl_c1p1_demo       |          95.4          |        34.3        |                  30.3                  |


* **B87**

| reference design    | Firmware size (kBytes) | SRAM size (kBytes) | deepsleep retention SRAM size (kBytes) |
| :------------------ | :--------------------: | :----------------: | :------------------------------------: |
| acl_peripheral_demo |          83.0          |        32.6        |                  28.9                  |
| acl_central_demo    |          74.8          |        37.5        |                   /                    |
| acl_connection_demo |          90.3          |        43.8        |                   /                    |
| acl_c1p1_demo       |          95.0          |        34.6        |                  30.4                  |


* **TC321X**

| reference design    | Firmware size (kBytes) | SRAM size (kBytes) | deepsleep retention SRAM size (kBytes) |
| :------------------ | :--------------------: | :----------------: | :------------------------------------: |
| acl_peripheral_demo |          91.8          |        34.9        |                  31.3                  |
| acl_central_demo    |          84.4          |        41.0        |                   /                    |
| acl_connection_demo |         100.1          |        47.5        |                   /                    |
| acl_c1p1_demo       |         104.9          |        37.9        |                  34.0                  |
| ble_remote          |         107.0          |        42.4        |                  37.5                  |
| eslp_esl_demo       |         162.6          |        49.2        |                  45.4                  |

- **TC123X**

| reference design    | Firmware size (kBytes) | SRAM size (kBytes) | deepsleep retention SRAM size (kBytes) |
| :------------------ | :--------------------: | :----------------: | :------------------------------------: |
| acl_peripheral_demo |          82.4          |        33.6        |                  30.2                  |
| acl_central_demo    |          75.3          |        40.1        |                   /                    |
| acl_connection_demo |          90.8          |        46.4        |                   /                    |
| acl_c1p1_demo       |          95.9          |        37.0        |                  32.8                  |

### Version

* SDK 版本: tc_ble_sdk_V4.0.2.4
* Chip 版本
    - B85: TLSR825X
    - B87: TLSR827X
    - TC321X (A0/A1/B0)
    - TC123X (A0)
* Hardware 版本
    - B85: C1T139A30_V1_2, C1T139A3_V2_0
    - B87: C1T197A30_V1_1, C1T201A3_V1_0
    - TC321X: C1T357A20_V1_1, C1T362A5_V1_0, C1T357A78_V1_0, C1T357A20_V2_1
    - TC123X: C1T414A20_V1_1
* Platform 版本
    - tc_platform_sdk V3.5.0
* Toolchain 版本
    - TC32 ELF GCC4.3 ( IDE: [Telink IoT Studio](https://www.telink-semi.com/development-tools) )

### Note

  - N/A

### Features

* **Chip**
    - (TC123X)： 支持 TC123X A0 芯片。
* **STIMER**
    - (TC321X)：新增接口stimer_get_lev_irq_status和stimer_clr_lev_irq_status用于获取/清除stimer track 32k中断和读取32k tick值完成中断。

### Bug Fixes

- (TC321X)：修复gpio_set_interrupt_risc0/1/2/3中，误清除其他中断的问题。
    - 详细描述：由于 |= 会保留所有已置 1 的位并写回，受 W1C (Write 1 to Clear) 机制影响，这会导致那些正在排队等待处理的中断标志位被误清除。
    - 修复效果：修复了误清除其他中断的问题。
    - 更新建议：使用 rsic irq 时 必须更新。

### Refactoring

* **ir**
    - (TC321X) 优化IR学习距离，提高红外信号接收性能，增强遥控器学习功能的可靠性。

### BREAKING CHANGES

* N/A.

### CodeSize

* **B85**

| reference design    | Firmware size (kBytes) | SRAM size (kBytes) | deepsleep retention SRAM size (kBytes) |
| :------------------ | :--------------------: | :----------------: | :------------------------------------: |
| acl_peripheral_demo |          83.5          |        32.5        |                  28.9                  |
| acl_central_demo    |          74.1          |        37.3        |                   /                    |
| acl_connection_demo |          89.2          |        43.6        |                   /                    |
| acl_c1p1_demo       |          95.4          |        34.3        |                  30.3                  |


* **B87**

| reference design    | Firmware size (kBytes) | SRAM size (kBytes) | deepsleep retention SRAM size (kBytes) |
| :------------------ | :--------------------: | :----------------: | :------------------------------------: |
| acl_peripheral_demo |          83.0          |        32.6        |                  28.9                  |
| acl_central_demo    |          74.8          |        37.5        |                   /                    |
| acl_connection_demo |          90.3          |        43.8        |                   /                    |
| acl_c1p1_demo       |          95.0          |        34.6        |                  30.4                  |


* **TC321X**

| reference design    | Firmware size (kBytes) | SRAM size (kBytes) | deepsleep retention SRAM size (kBytes) |
| :------------------ | :--------------------: | :----------------: | :------------------------------------: |
| acl_peripheral_demo |          91.8          |        34.9        |                  31.3                  |
| acl_central_demo    |          84.4          |        41.0        |                   /                    |
| acl_connection_demo |         100.1          |        47.5        |                   /                    |
| acl_c1p1_demo       |         104.9          |        37.9        |                  34.0                  |
| ble_remote          |         107.0          |        42.4        |                  37.5                  |
| eslp_esl_demo       |         162.6          |        49.2        |                  45.4                  |

- **TC123X**

| reference design    | Firmware size (kBytes) | SRAM size (kBytes) | deepsleep retention SRAM size (kBytes) |
| :------------------ | :--------------------: | :----------------: | :------------------------------------: |
| acl_peripheral_demo |          82.4          |        33.6        |                  30.2                  |
| acl_central_demo    |          75.3          |        40.1        |                   /                    |
| acl_connection_demo |          90.8          |        46.4        |                   /                    |
| acl_c1p1_demo       |          95.9          |        37.0        |                  32.8                  |



# V4.0.2.3(PR)

### Version
* SDK version: tc_ble_sdk_V4.0.2.3
* Chip Version
  - B85: TLSR825X
  - B87: TLSR827X
  - TC321X (A0/A1/B0)
* Hardware Version
  - B85: C1T139A30_V1_2, C1T139A3_V2_0
  - B87: C1T197A30_V1_1, C1T201A3_V1_0
  - TC321X: C1T357A20_V1_1, C1T362A5_V1_0, C1T357A78_V1_0, C1T357A20_V2_1
* Platform Version
  - tc_platform_sdk V3.4.0
* Toolchain Version
  - TC32 ELF GCC4.3 ( IDE: [Telink IoT Studio](https://www.telink-semi.com/development-tools) )

### Note
- (TC321X): The function to retain the values of analog registers 0x3b and 0x3c after a software reboot has been restored. As a result, the low battery check logic is now aligned with the B85 and B87 platforms, using bit 0 of register 0x3b as the low battery check flag: the "LOW_BATT_FLG" is cleared when voltage is normal, and set when voltage is abnormal. On first power-up, the system can operate normally if the voltage is above 2.0 V; if it enters deep sleep mode due to voltage dropping below 2.0 V, the minimum voltage required to resume operation is increased to 2.2 V. Note that enabling this feature requires adding a "reboot_data" section.

### Features
- **Chip**
  - (TC321X) Supported chip TC321X B0.

- **Application**
  - (B85/B87/TC321X): Added new flash models and implement protection mechanisms for it.
  - (TC321X): Modified the low battery check logic to be consistent with the B85 and B87 platforms.
  - (TC321X): Added voltage calibration functionality for the TC321X B0.

### Bug Fixes
- **PM**
  - For TC321X
    - Fixed an issue where failure to enter sleep mode due to the wake-up key being pressed could result in disconnection.
      - Detailed Description: In key-wakeup mode, if the system detects that the key is already pressed when attempting to enter sleep, sleep entry is correctly aborted. However, a flaw in the error handling logic previously caused the interrupt mask to be lost, leading to communication disconnection.
      - After Fix: The device now operates normally and no longer disconnects when sleep entry is prevented by a pressed key.
      - Update Recommendation: Recommended to update.

- **Analog Register**
  - For TC321X
    - Fixed the issue where analog registers 0x3b (PM_ANA_REG_POWER_ON_CLR_BUF1) and 0x3c (PM_ANA_REG_POWER_ON_CLR_BUF2) were reset to their default values after software reboot.
      - Detailed Description: When the chip recovered from a reboot state, registers 0x3b and 0x3c were restored to their default values, resulting in loss of stored data.
      - After Fix: After the fix, when the chip recovers from a reboot state, registers 0x3b and 0x3c will retain their pre-reboot values.
      - Update Recommendation: Recommended to update.

- **Scan**
  - For B85/TC321X
    - Fix the issue where the TIFS timing for sending scan request and connect indication is inaccurate when operating as a central device.
      - Detailed Description: When the system clock frequency is below 48 MHz and operating as a central device, the TIFS timing for the transmitted scan request and connect indication is inaccurate.
      - After Fix: The TIFS timing for the transmitted scan request and connect indication is accurate.
      - Update Recommendation: Evaluate if needed.

  - For B85/B87/TC321X
    - Fixed incorrect SCA value in the Connect Indication packet sent when acting as a central device.
      - Detailed Description: The SCA (Clock Accuracy) value in the Connect Indication packet was incorrect when the device acted as a central.
      - After Fix:  The SCA value in the Connect Indication packet is now correct.
      - Update Recommendation: Evaluate if needed.

### Refactoring
- **Application**
  - (TC321X): To make it more convenient for customers to configure the 32k watchdog, the handling of disabling the 32k watchdog is moved out of cpu_wakeup_init and placed after the execution of the cpu_wakeup_init function.
  - (TC321X): Clean up compiler errors when UI_LED_ENABLE is disabled while REMOTE_IR_ENABLE or REMOTE_IR_LEARN_ENABLE is enabled in ble_remote reference design.
  - (B85/B87/TC321X): Move the configuration of UART_PRINT_DEBUG_ENABLE from app_config.h to the individual configuration files of each board, and add a check for DEBUG_INFO_TX_PIN not being set in application/print/putchar.c.
  - (TC321X): Change the default board number selection for TC321X to BOARD_TC321X_EVK_C1T357A20_V2_1. 
  - (B85/B87/TC321X): Remove the setting of blc_ll_setMaxAdvDelay_for_AdvEvent(MAX_DELAY_0MS)in acl_c1p1_demo and acl_peripheral_demo.

* **HCI**
  - (B85/B87/TC321X): Clean up comments in hci.h, hci_cmd.h, and hci_const.h.

- **link**
  - (TC321X): Add a new section "reboot_data".

### BREAKING CHANGES
* N/A.

### CodeSize

* **B85**

| reference design                    | Firmware size (kBytes)    | SRAM size (kBytes)           | deepsleep retention SRAM size (kBytes) |
| :-------------                      | :-----------------------: | :--------------------------: | :-----------------------------------:  |
| acl_peripheral_demo                 | 83.5                      | 32.5                         | 28.9                                   |
| acl_central_demo                    | 74.1                      | 37.3                         | /                                      |
| acl_connection_demo                 | 89.2                      | 43.6                         | /                                      |
| acl_c1p1_demo                       | 95.4                      | 34.3                         | 30.3                                   |


* **B87**

| reference design                    | Firmware size (kBytes)    | SRAM size (kBytes)           | deepsleep retention SRAM size (kBytes) |
| :-------------                      | :-----------------------: | :--------------------------: | :-----------------------------------:  |
| acl_peripheral_demo                 | 83.0                      | 32.6                         | 28.9                                   |
| acl_central_demo                    | 74.8                      | 37.5                         | /                                      |
| acl_connection_demo                 | 90.3                      | 43.8                         | /                                      |
| acl_c1p1_demo                       | 95.0                      | 34.6                         | 30.4                                   |


* **TC321X**

| reference design                    | Firmware size (kBytes)    | SRAM size (kBytes)           | deepsleep retention SRAM size (kBytes) |
| :-------------                      | :-----------------------: | :--------------------------: | :-----------------------------------:  |
| acl_peripheral_demo                 | 91.8                      | 34.9                         | 31.3                                   |
| acl_central_demo                    | 82.9                      | 39.8                         | /                                      |
| acl_connection_demo                 | 98.7                      | 46.3                         | /                                      |
| acl_c1p1_demo                       | 103.5                     | 36.7                         | 32.7                                   |
| ble_remote                          | 105.6                     | 41.2                         | 36.3                                   |
| eslp_esl_demo                       | 163.0                     | 49.1                         | 45.3                                  |


### Version

* SDK 版本: tc_ble_sdk_V4.0.2.3
* Chip 版本
  - B85: TLSR825X
  - B87: TLSR827X
  - TC321X (A0/A1/B0)
* Hardware 版本
  - B85: C1T139A30_V1_2, C1T139A3_V2_0
  - B87: C1T197A30_V1_1, C1T201A3_V1_0
  - TC321X: C1T357A20_V1_1, C1T362A5_V1_0, C1T357A78_V1_0, C1T357A20_V2_1
* Platform 版本
  - tc_platform_sdk V3.4.0
* Toolchain 版本
  - TC32 ELF GCC4.3 ( IDE: [Telink IoT Studio](https://www.telink-semi.com/development-tools) )

### Note
  - (TC321X)：现已恢复TC321X模拟寄存器0x3b和0x3c在软件复位后的值保留功能，因此将其低压检测逻辑调整为与B85及B87平台保持一致，并以0x3b模拟寄存器的BIT(0)作为低压检测的标志位：电压正常时清除“LOW_BATT_FLG”标志位，异常时则置位该标志。系统首次上电时，电压高于2.0V即可正常运行；若因电压低于2.0V进入deep sleep状态，则再次恢复工作所需的电压阈值提升至2.2V。需要注意，支持此功能需要添加“reboot_data”段。

### Features
* **Chip**
  - (TC321X)：支持 TC321X B0 芯片。

* **Application**
  - (B85/B87/TC321X)：增加支持的Flash型号并为其添加保护处理。
  - (TC321X)：修改低压检测逻辑，与B85及B87平台保持一致。
  - (TC321X)：为TC321X B0芯片添加电压校准功能。

### Bug Fixes
- **PM**
  - For TC321X
    - 修复设置为按键唤醒时，若因按键在唤醒态导致没能进入睡眠，会导致断连。
	  - 详细描述：当设置为睡眠按键唤醒时，如果进入睡眠时按键恰好处于按下的状态，那么将禁止进入睡眠，但是由于错误的处理，导致中断mask丢失，造成断连。
	  - 修复效果：当由于按键按下未进入睡眠时，程序正常工作不再出现断连。
	  - 更新建议：建议更新。

- **Analog Register**
  - For TC321X
    - 修复芯片重启后，0x3b(PM_ANA_REG_POWER_ON_CLR_BUF1) 与 0x3c(PM_ANA_REG_POWER_ON_CLR_BUF2) 模拟寄存器被重置为默认值的问题。
	  - 详细描述：当芯片从软件 reboot 状态恢复时，0x3b 与 0x3c 模拟寄存器会被恢复为默认值，导致存储的值丢失。
	  - 修复效果：当芯片从软件 reboot 状态恢复时，0x3b 与 0x3c 模拟寄存器仍保留为软件 reboot 之前的值。
	  - 更新建议：建议更新。

- **Scan**
  - For B85/TC321X
    - 修复作为central端时，发送scan req和connect ind的TIFS不准的问题。
      - 详细描述：当主频低于48M且作为central端时，发送的scan request和connect indication的TIFS不准。
      - 修复效果：发送的scan request和connect indication的TIFS是准确的。
      - 更新建议：自行评估。

  - For B85/B87/TC321X
    - 修复作为central端时，发送的connect ind包中的SCA值错误的问题。
      - 详细描述：当作为central端时，发送的connect indication包中的SCA(Clock Accuracy)值错误。
      - 修复效果：发送的connect indication包中的SCA值正确。
      - 更新建议：自行评估。

### Refactoring
* **Application**
  - (TC321X): 为了更方便客户对32k watchdog的配置，将关闭32k watchdog的处理从cpu_wakeup_init中移出，并放置在cpu_wakeup_init函数执行结束之后。
  - (TC321X)：清理在ble_remote参考设计中禁用 UI_LED_ENABLE 并启用 REMOTE_IR_ENABLE 和 REMOTE_IR_LEARN_ENABLE时的编译错误。
  - (B85/B87/TC321X)：将 UART_PRINT_DEBUG_ENABLE 的配置从 app_config.h 移至各 board 独立配置文件中，并在 application/print/putchar.c 中添加未设置 DEBUG_INFO_TX_PIN 的检查。
  - (TC321X)：将 TC321X 的默认板号选择修改为BOARD_TC321X_EVK_C1T357A20_V2_1。
  - (B85/B87/TC321X)：移除acl_c1p1_demo和acl_peripheral_demo中blc_ll_setMaxAdvDelay_for_AdvEvent(MAX_DELAY_0MS)的设置。

* **HCI**
  - (B85/B87/TC321X)：清理 hci.h、hci_cmd.h 和 hci_const.h 中的注释。

- **link**
  - (TC321X): 添加"reboot_data" 段。

### BREAKING CHANGES
* N/A.

### CodeSize

* **B85**

| reference design                    | Firmware size (kBytes)    | SRAM size (kBytes)           | deepsleep retention SRAM size (kBytes) |
| :-------------                      | :-----------------------: | :--------------------------: | :-----------------------------------:  |
| acl_peripheral_demo                 | 83.5                      | 32.5                         | 28.9                                   |
| acl_central_demo                    | 74.1                      | 37.3                         | /                                      |
| acl_connection_demo                 | 89.2                      | 43.6                         | /                                      |
| acl_c1p1_demo                       | 95.4                      | 34.3                         | 30.3                                   |


* **B87**

| reference design                    | Firmware size (kBytes)    | SRAM size (kBytes)           | deepsleep retention SRAM size (kBytes) |
| :-------------                      | :-----------------------: | :--------------------------: | :-----------------------------------:  |
| acl_peripheral_demo                 | 83.0                      | 32.6                         | 28.9                                   |
| acl_central_demo                    | 74.8                      | 37.5                         | /                                      |
| acl_connection_demo                 | 90.3                      | 43.8                         | /                                      |
| acl_c1p1_demo                       | 95.0                      | 34.6                         | 30.4                                   |


* **TC321X**

| reference design                    | Firmware size (kBytes)    | SRAM size (kBytes)           | deepsleep retention SRAM size (kBytes) |
| :-------------                      | :-----------------------: | :--------------------------: | :-----------------------------------:  |
| acl_peripheral_demo                 | 91.8                      | 34.9                         | 31.3                                   |
| acl_central_demo                    | 82.9                      | 39.8                         | /                                      |
| acl_connection_demo                 | 98.7                      | 46.3                         | /                                      |
| acl_c1p1_demo                       | 103.5                     | 36.7                         | 32.7                                   |
| ble_remote                          | 105.6                     | 41.2                         | 36.3                                   |
| eslp_esl_demo                       | 163.0                     | 49.1                         | 45.3                                   |



# V4.0.2.2(PR)

### Version
* SDK version: tc_ble_sdk V4.0.2.2
* Chip Version
  - B85: TLSR825X
  - B87: TLSR827X
  - TC321X (A0/A1)
* Hardware Version
  - B85: C1T139A30_V1_2, C1T139A3_V2_0
  - B87: C1T197A30_V1_1, C1T201A3_V1_0
  - TC321X: C1T357A20_V1_1, C1T362A5_V1_0, C1T357A78_V1_0
* Platform Version
  - tc_platform_sdk V3.3.1
* Toolchain Version
  - TC32 ELF GCC4.3 ( IDE: [Telink IoT Studio](https://www.telink-semi.com/development-tools) )

### Note
* (TC321X) Since the analog registers of TC321X are cleared after a software reboot, watchdog reboot or deep sleep, the judgment logic for low battery check has been modified. The flag bit `LOW_BATT_FLG` is set when the voltage is normal and cleared when it is abnormal. As a result, during the first power-up, the voltage must be above 2.2V(user configurable) for the program to run; otherwise, it will enter deep sleep mode.

### Known issue
* For TC321X, in the ble_remote reference design, after switching the key mode to IR mode, if the chip enters deep sleep and then wakes up, the key mode state will be lost. It is necessary to reconfigure it to IR mode.

### Features
* **Chip**
  - Support TC321X chip A1 version.

* **Application**
  - Add ADC calibration in TC321X.
  - TC321X ble_remote reference design supports IR Learning.
  - For TC321X, add the eslp_esl_demo project, which supports the ESL(Electronic Shelf Label) Server function.
  - For TC321X, add the ESL image display board `C1T357A78.h` in the "vendor/common/boards" folder.
  
* **Controller**
  - Add PAwR(Periodic Advertising with Responses):
      * Add `PAwR_sync.h`  in the folder "stack/ble/controller/ll/prdadv".
  - Add PAST(Periodic Advertising Sync Transfer):
      * Add the new folder "stack/ble/controller/ll/past".

* **Host**
  - Add an API `blc_smp_searchBondingCentralDevice_by_PeerMacAddress()` to obtain bonding information according to the central's address and address type.
  - Add an API `blc_smp_deleteBondingCentralInfo_by_PeerMacAddress()` to delete bonding central information according to the peer device address and device address type.
  - Add the API `blc_l2cap_pktHandler_V1()` for ESL to handle L2CAP data.
  - For TC321X, add `stack/ble/profile`,`stack/ble/host/att` and `stack/ble/host/gatt` folders to support the ESL Server function.

### Bug Fixes
* **Application**
  - Fixed (TC321X): Enabling `APP_BATT_CHECK_ENABLE` leads to increased current consumption in deep sleep mode.

* **Controller**
  - Fixed (B85/B87/TC321X): For the `TEST_BLE_PHY` reference design in feature_test, when switching from 1M PHY to 2M PHY, the 2M PHY can not work properly.
  - Fixed (B85/B87/TC321X): Frequent GPIO wake-up will cause the disconnection issue when `BLE_APP_PM_ENABLE` is enabled.

* **CoC** 
  - Fixed (B85/B87/TC321X): The parameter check is incorrect when establishing new CoC (Connection-oriented channels) channels.

* **Driver**
  - Fixed (TC321X A0): MCU reboot failure after OTA when calling start_reboot.

### Refactoring
* **Application**
  - (TC321X) Delete Audio DMIC setting.
  - (TC321X) Optimize the pop noise issue when audio is turned on, and disable the audio module after audio ends to reduce power consumption.
  - (B85/B87/TC321X) When the `flash_mid` acquisition fails or no matching MID value is found, set `blc_flashProt.init_err = 1` to indicate a flash protection initialization failure.
  - (B85/B87/TC321X) Place the variable `tick_adv_rpt` in the "retention_data" sector to prevent it from being reset after deep retention sleep.
  - (TC321X) Remove `wd_32k_stop()` in acl_c1p1_demo initialization, which has already been handled in the library.
  - (TC321X) Modify the default setting of ​DEBUG_GPIO​ in `​C1T357A20.h`.
  - (TC321X) Modify the low battery check GPIO pin in both ​`C1T357A20.h​` and ​`C1T362A5.h`​ to `GPIO_PB5`.
  
* **Host**
  - (B85/B87/TC321X) Move the contents of the "stack/ble/host/attr" folder to "stack/ble/host/att/att_v0" folder.
  - (TC321X) Add ESL function related header file references in `ble_host.h`.
  
* **Controller**
  - (B85/B87/TC321X) Optimize the SRAM size for c1p1.
  - (B85/B87/TC321X) Clean the master and slave name in the controller:
    - Rename API `blc_ll_getCurrentMasterRoleNumber()` to `blc_ll_getCurrentCentralRoleNumber()`.
    - Rename API `blc_ll_getCurrentSlaveRoleNumber()` to `blc_ll_getCurrentPeripheralRoleNumber()`.
    - Add macro definitions `blc_ll_getCurrentSlaveRoleNumber()` and `blc_ll_getCurrentMasterRoleNumber()` in `contr_comp.h` for compatibility.
  - Remove the duplicate definition of the API `blc_ll_initLegacyAdvertising_module()` in `leg_adv.h`.
  - (B85/B87/TC321X) Modify the definition of `PERD_ADV_PARAM_LENGTH` to 456.
  - (TC321X) Add PAwR and PAST header file references to `ble_controller.h`.
  
* **HCI**
  - (TC321X) Add command and event definitions for the PAwR and PAST HCI interfaces to `hci_const.h`, `hci_cmd.h`, and `hci_event.h`.

* **Link & Startup**
  - (TC321X) Add a new sector "platform_func" to store the platform data.
  - (B85/B87) Add a new sector "cstartup_ram_funcs".
  - (B85/B87/TC321X) Move the functions in `div_mod.S` from the "ram_code" sector to "cstartup_ram_funcs" sector.
  - (TC321X) Add RF software configuration invocation interface `rf_sw_config()` in the `cstartup_TC321X.S`.

### BREAKING CHANGES
* N/A.

### CodeSize

* **B85**
  * acl_peripheral_demo
    - Firmware size: 83.5 kBytes
    - SRAM size: 32.5 kBytes
    - deepsleep retention SRAM size: 28.9 kBytes
  * acl_central_demo
    - Firmware size: 73.9 kBytes
    - SRAM size: 37.1 kBytes
  * acl_connection_demo
    - Firmware size: 89.2 kBytes
    - SRAM size: 43.6 kBytes
  * acl_c1p1_demo
    - Firmware size: 95.4 kBytes
    - SRAM size: 34.3 kBytes
    - deepsleep retention SRAM size: 30.3 kBytes

* **B87**
  * acl_peripheral_demo
    - Firmware size: 83.0 kBytes
    - SRAM size: 32.5 kBytes
    - deepsleep retention SRAM size: 29.0 kBytes
  * acl_central_demo
    - Firmware size: 74.7 kBytes
    - SRAM size: 37.5 kBytes
  * acl_connection_demo
    - Firmware size: 90.3 kBytes
    - SRAM size: 43.8 kBytes
  * acl_c1p1_demo
    - Firmware size: 95.1 kBytes
    - SRAM size: 34.6 kBytes
    - deepsleep retention SRAM size: 30.3 kBytes

* **TC321X**
  * acl_peripheral_demo
    - Firmware size: 88.2 kBytes
    - SRAM size: 33.4 kBytes
    - deepsleep retention SRAM size: 30.0 kBytes
  * acl_central_demo
    - Firmware size: 79.6 kBytes
    - SRAM size: 38.5 kBytes
  * acl_connection_demo
    - Firmware size: 95.1 kBytes
    - SRAM size: 44.8 kBytes
  * acl_c1p1_demo
    - Firmware size: 100.0 kBytes
    - SRAM size: 35.2 kBytes
    - deepsleep retention SRAM size: 31.3 kBytes
  * ble_remote
    - Firmware size: 102.2 kBytes
    - SRAM size: 39.9 kBytes
    - deepsleep retention SRAM size: 34.9 kBytes
  * eslp_esl_demo
    - Firmware size: 158.2 kBytes
    - SRAM size: 47.4 kBytes
    - deepsleep retention SRAM size: 43.7 kBytes

### Version

* SDK 版本: tc_ble_sdk V4.0.2.2
* Chip 版本
  - B85: TLSR825X
  - B87: TLSR827X
  - TC321X (A0/A1)
* Hardware 版本
  - B85: C1T139A30_V1_2, C1T139A3_V2_0
  - B87: C1T197A30_V1_1, C1T201A3_V1_0
  - TC321X: C1T357A20_V1_1, C1T362A5_V1_0, C1T357A78_V1_0
* Platform 版本
  - tc_platform_sdk V3.3.1
* Toolchain 版本
  - TC32 ELF GCC4.3 ( IDE: [Telink IoT Studio](https://www.telink-semi.com/development-tools) )

### Note
* (TC321X) 由于TC321X的模拟寄存器在软件复位、看门狗复位或deep sleep后会清掉，因此修改了低压检测的判断逻辑，电压正常时写入标志位`LOW_BATT_FLG`，异常时清除该标志位。所造成的影响是，第一次上电电压需要高于2.2V(用户可配置)才能使程序运行，否则会直接进入deep sleep状态。

### Known issue
* 对于TC321X，在ble_remote中按键模式切换为IR模式后，如果芯片进入deep sleep，唤醒回来后会丢失按键模式状态，需要重新设置为IR模式。

### Features
* **Chip**
  - 支持 TC321X A1版本芯片。

* **Application**
  - 在 TC321X 中添加ADC校准。
  - TC321X ble_remote 参考设计支持IR学习。
  - 对于 TC321X，新增 eslp_esl_demo 工程，支持 ESL(Electronic Shelf Label) Server功能。
  - 对于 TC321X，在文件夹 "vendor/common/boards" 中添加`C1T357A78.h` 文件，支持 ESL 的图片显示功能。

* **Controller**
  - 添加 PAwR(Periodic Advertising with Responses) 功能：
      - 在文件夹 "stack/ble/controller/ll/prdadv" 中添加了`PAwR_sync.h` 文件。
  - 添加 PAST(Periodic Advertising Sync Transfer)功能：
      - 新增文件夹 "stack/ble/controller/ll/past"。

* **Host**
  - 添加 `blc_smp_searchBondingCentralDevice_by_PeerMacAddress()` 接口，用于根据主机端设备地址和地址类型获取绑定信息。
  - 添加 `blc_smp_deleteBondingCentralInfo_by_PeerMacAddress()` 接口，用于根据对端设备地址和地址类型删除绑定的主机端信息。
  - 添加 `blc_l2cap_pktHandler_V1()` 接口，用于处理ESL L2CAP层的数据。
  - 对于TC321X，新增文件夹 "stack/ble/profile"、"stack/ble/host/att"和"stack/ble/host/gatt"文件夹，支持 ESL Server功能。

### Bug Fixes
* **Application**
  - 修复（TC321X）：开启	`APP_BATT_CHECK_ENABLE`后，deep sleep模式下电流过大。

* **Controller**
  - 修复（B85/B87/TC321X）：在feature_test的`TEST_BLE_PHY`参考设计中，从1M PHY切换到2M PHY时，2M PHY无法正常工作。
  - 修复（B85/B87/TC321X）：当使能`BLE_APP_PM_ENABLE`时，频繁GPIO唤醒将导致断连。

* **CoC** 
  - 修复：建立新CoC通道时参数检查错误。

* **Driver**
  - 修复 (TC321X A0)：OTA结束后调用`start_reboot()`函数无法正常重启MCU的问题。

### Refactoring
* **Application**
  - (TC321X) 删除 Audio DMIC 设置。
  - (TC321X) 优化当开启语音时的POP噪声问题，并在语音结束后关闭语音模块以降低功耗。
  - (B85/B87/TC321X) 当 `flash_mid` 获取失败或未找到匹配的 MID 值时，设置 `blc_flashProt.init_err = 1`， 表示 flash 保护初始化失败。
  - (B85/B87/TC321X) 将变量`tick_adv_rpt`放到"retention_data"段，防止其在deep retention sleep后重置。
  - (TC321X) 移除acl_c1p1_demo初始化中的`wd_32k_stop()`，该功能已在库中处理。
  - (TC321X) 修改 `C1T357A20.h` 中默认设置的DEBUG_GPIO。
  - (TC321X) 将`C1T357A20.h` 和 `C1T362A5.h` 中的低压检测的GPIO检测口修改为`GPIO_PB5`。

* **Host**
  - (B85/B87/TC321X) 将"stack/ble/host/attr"文件夹下的内容移动到"stack/ble/host/att/att_v0"文件夹。
  - (TC321X) 在`ble_host.h`中增加ESL功能相关头文件引用。
  
* **Controller**
  - (B85/B87/TC321X) 优化 c1p1 的 SRAM 大小。
  - (B85/B87/TC321X) 清理 controller 中的 master 和 slave 命名：
    - 将 `blc_ll_getCurrentMasterRoleNumber()` 重命名为 `blc_ll_getCurrentCentralRoleNumber()`。
    - 将 `blc_ll_getCurrentSlaveRoleNumber()` 重命名为 `blc_ll_getCurrentPeripheralRoleNumber()`。
    - 在`contr_comp.h`中添加宏定义`blc_ll_getCurrentSlaveRoleNumber()`和`blc_ll_getCurrentMasterRoleNumber()`进行兼容。
  - (B85/B87/TC321X) 移除`leg_adv.h`中重复的API `blc_ll_initLegacyAdvertising_module()`的定义。
  - (B85/B87/TC321X) 将`PERD_ADV_PARAM_LENGTH`的定义修改为456。
  - (TC321X) 在`ble_controller.h`增加PAwR和PAST头文件引用。
  
* **HCI**
  - (TC321X) 在`hci_const.h`、`hci_cmd.h`和`hci_event.h`中增加PAwR和PAST HCI接口相关的Command和Event定义。

* **Link & Startup**
  - (TC321X) 添加"platform_func"段，用于存储平台数据。
  - (B85/B87) 添加"cstartup_ram_funcs" 段。
  - (B85/B87/TC321X) 将 `div_mod.S` 中的函数从 "ram_code" 段移动到 "cstartup_ram_funcs" 段。
  - (TC321X) 在`cstartup_TC321X.S`中添加 RF 软件配置调用接口`rf_sw_config()`。

### BREAKING CHANGES
* N/A.

### CodeSize
* **B85**
  * acl_peripheral_demo
    - Firmware size: 83.5 kBytes
    - SRAM size: 32.5 kBytes
    - deepsleep retention SRAM size: 28.9 kBytes
  * acl_central_demo
    - Firmware size: 73.9 kBytes
    - SRAM size: 37.1 kBytes
  * acl_connection_demo
    - Firmware size: 89.2 kBytes
    - SRAM size: 43.6 kBytes
  * acl_c1p1_demo
    - Firmware size: 95.4 kBytes
    - SRAM size: 34.3 kBytes
    - deepsleep retention SRAM size: 30.3 kBytes

* **B87**
  * acl_peripheral_demo
    - Firmware size: 83.0 kBytes
    - SRAM size: 32.5 kBytes
    - deepsleep retention SRAM size: 29.0 kBytes
  * acl_central_demo
    - Firmware size: 74.7 kBytes
    - SRAM size: 37.5 kBytes
  * acl_connection_demo
    - Firmware size: 90.3 kBytes
    - SRAM size: 43.8 kBytes
  * acl_c1p1_demo
    - Firmware size: 95.1 kBytes
    - SRAM size: 34.6 kBytes
    - deepsleep retention SRAM size: 30.3 kBytes

* **TC321X**
  * acl_peripheral_demo
    - Firmware size: 88.2 kBytes
    - SRAM size: 33.4 kBytes
    - deepsleep retention SRAM size: 30.0 kBytes
  * acl_central_demo
    - Firmware size: 79.6 kBytes
    - SRAM size: 38.5 kBytes
  * acl_connection_demo
    - Firmware size: 95.1 kBytes
    - SRAM size: 44.8 kBytes
  * acl_c1p1_demo
    - Firmware size: 100.0 kBytes
    - SRAM size: 35.2 kBytes
    - deepsleep retention SRAM size: 31.3 kBytes
  * ble_remote
    - Firmware size: 102.2 kBytes
    - SRAM size: 39.9 kBytes
    - deepsleep retention SRAM size: 34.9 kBytes
  * eslp_esl_demo
    - Firmware size: 158.2 kBytes
    - SRAM size: 47.4 kBytes
    - deepsleep retention SRAM size: 43.7 kBytes



# V4.0.2.1(PR)

### Version
* SDK version: tc_ble_sdk V4.0.2.1
* Chip Version
  - B85: TLSR825X
  - B87: TLSR827X
  - TC321X (A0)
* Hardware Version
  - B85: C1T139A30_V1_2, C1T139A3_V2_0
  - B87: C1T197A30_V1_1, C1T201A3_V1_0
  - TC321X: C1T357A20_V1_1, C1T362A5_V1_0
* Platform Version
  - tc_platform_sdk V3.1.0
* Toolchain Version
  - TC32 ELF GCC4.3 ( IDE: [Telink IDE](https://wiki.telink-semi.cn/wiki/IDE-and-Tools/IDE-for-TLSR8-Chips/)/ [TelinkIoTStudio_V2025.2](https://doc.telink-semi.cn/tools/telink_iot_studio/TelinkIoTStudio_V2025.2.zip) )

### Features
* **Application**
  - Add demo "ble_remote" into TC321X, which supports "TL_AUDIO_RCU_ADPCM_GATT_TELINK" audio mode.
  - Add ble_controller demo.

### Bug Fixes
* **Application**
  - Fix(TC321X): The flash information is not initialized normally when enabling macro "APP_FLASH_PROTECTION_ENABLE" and using Flash "P25Q80SU".
  - Fix: Fix compile error when enabling macro "APP_BATT_CHECK_ENABLE".

* **PM**
  - Fix(TC321X): The MCU can not be waken up normally when using long suspend sleep mode.

### Refactoring
* **Application**
  - Modify "USED_DEEP_ANA_REG" setting in "acl_c1p1_demo", "acl_peripheral_demo" and "acl_connection_demo".

### BREAKING CHANGES
* N/A.

### Flash
* **B85**
  - ZB25WD40B
  - ZB25WD80B
  - GD25LD40C/GD25LD40E
  - GD25LD80C/GD25LD80E

* **B87**
  - GD25LD40C/GD25LD40E
  - GD25LD80C/GD25LD80E
  - ZB25WD40B
  - ZB25WD80B

* **TC321X**
  - P25D40SU
  - GD25LD40EGEG (Not Test)
  - P25Q80SU
  - P25Q16SU

### CodeSize
* **B85**
  * acl_peripheral_demo
    - Firmware size: 81.4 kBytes
    - SRAM size: 31.9 kBytes
    - deepsleep retention SRAM size: 28.3 kBytes
  * acl_central_demo
    - Firmware size: 72.8 kBytes
    - SRAM size: 37.0 kBytes
  * acl_connection_demo
    - Firmware size: 87.3 kBytes
    - SRAM size: 43.0 kBytes
  * acl_c1p1_demo
    - Firmware size: 93.4 kBytes
    - SRAM size: 36.0 kBytes
    - deepsleep retention SRAM size: 31.9 kBytes

* **B87**
  * acl_peripheral_demo
    - Firmware size: 79.4 kBytes
    - SRAM size: 31.7 kBytes
    - deepsleep retention SRAM size: 28.1 kBytes
  * acl_central_demo
    - Firmware size: 71.8 kBytes
    - SRAM size: 37.0 kBytes
  * acl_connection_demo
    - Firmware size: 91.2 kBytes
    - SRAM size: 43.0 kBytes
  * acl_c1p1_demo
    - Firmware size: 91.3 kBytes
    - SRAM size: 35.8 kBytes
    - deepsleep retention SRAM size: 31.7 kBytes

* **TC321X**
  * acl_peripheral_demo
    - Firmware size: 79.3 kBytes
    - SRAM size: 31.8 kBytes
    - deepsleep retention SRAM size: 28.3 kBytes
  * acl_central_demo
    - Firmware size: 71.6 kBytes
    - SRAM size: 37.3 kBytes
  * acl_connection_demo
    - Firmware size: 86.7 kBytes
    - SRAM size: 43.3 kBytes
  * acl_c1p1_demo
    - Firmware size: 91.5 kBytes
    - SRAM size: 35.9 kBytes
    - deepsleep retention SRAM size: 32.0 kBytes
  * ble_remote
    - Firmware size: 95.5 kBytes
    - SRAM size: 40.4 kBytes
    - deepsleep retention SRAM size: 35.5 kBytes

### Version
* SDK 版本: tc_ble_sdk V4.0.2.1
* Chip 版本
  - B85: TLSR825X
  - B87: TLSR827X
  - TC321X (A0)
* Hardware 版本
  - B85: C1T139A30_V1_2, C1T139A3_V2_0
  - B87: C1T197A30_V1_1, C1T201A3_V1_0
  - TC321X: C1T357A20_V1_1, C1T362A5_V1_0
* Platform 版本
  - tc_platform_sdk V3.1.0
* Toolchain 版本
  - TC32 ELF GCC4.3 ( IDE: [Telink IDE](https://wiki.telink-semi.cn/wiki/IDE-and-Tools/IDE-for-TLSR8-Chips/)/ [TelinkIoTStudio_V2025.2](https://doc.telink-semi.cn/tools/telink_iot_studio/TelinkIoTStudio_V2025.2.zip) )

### Features
* **Application**
  - 在TC321X中添加例程“ble_remote”，支持“TL_AUDIO_RCU_ADPCM_GATT_TELINK” audio模式。
  - 添加ble_controller demo。

### Bug Fixes
* **Application**
  - 修复（TC321X）：使能宏“APP_FLASH_PROTECTION_ENABLE”，且使用flash“P25Q80SU”时，flash信息不能正常初始化。
  - Fix: 使能宏“APP_BATT_CHECK_ENABLE”时的编译错误。

* **PM**
  - 修复（TC321X）：使用long suspend休眠模式时，MCU无法正常唤醒。

### Refactoring
* **Application**
  - 修改“acl_c1p1_demo”、“acl_peripheral_demo”和“acl_connection_demo”中的“USED_DEEP_ANA_REG”设置。

### BREAKING CHANGES
* N/A.

### Flash
* **B85**
  - ZB25WD40B
  - ZB25WD80B
  - GD25LD40C/GD25LD40E
  - GD25LD80C/GD25LD80E

* **B87**
  - GD25LD40C/GD25LD40E
  - GD25LD80C/GD25LD80E
  - ZB25WD40B
  - ZB25WD80B

* **TC321X**
  - P25D40SU
  - GD25LD40EGEG （未测试）
  - P25Q80SU
  - P25Q16SU

### CodeSize
* **B85**
  * acl_peripheral_demo
    - Firmware size: 81.4 kBytes
    - SRAM size: 31.9 kBytes
    - deepsleep retention SRAM size: 28.3 kBytes
  * acl_central_demo
    - Firmware size: 72.8 kBytes
    - SRAM size: 37.0 kBytes
  * acl_connection_demo
    - Firmware size: 87.3 kBytes
    - SRAM size: 43.0 kBytes
  * acl_c1p1_demo
    - Firmware size: 93.4 kBytes
    - SRAM size: 36.0 kBytes
    - deepsleep retention SRAM size: 31.9 kBytes

* **B87**
  * acl_peripheral_demo
    - Firmware size: 79.4 kBytes
    - SRAM size: 31.7 kBytes
    - deepsleep retention SRAM size: 28.1 kBytes
  * acl_central_demo
    - Firmware size: 71.8 kBytes
    - SRAM size: 37.0 kBytes
  * acl_connection_demo
    - Firmware size: 91.2 kBytes
    - SRAM size: 43.0 kBytes
  * acl_c1p1_demo
    - Firmware size: 91.3 kBytes
    - SRAM size: 35.8 kBytes
    - deepsleep retention SRAM size: 31.7 kBytes

* **TC321X**
  * acl_peripheral_demo
    - Firmware size: 79.3 kBytes
    - SRAM size: 31.8 kBytes
    - deepsleep retention SRAM size: 28.3 kBytes
  * acl_central_demo
    - Firmware size: 71.6 kBytes
    - SRAM size: 37.3 kBytes
  * acl_connection_demo
    - Firmware size: 86.7 kBytes
    - SRAM size: 43.3 kBytes
  * acl_c1p1_demo
    - Firmware size: 91.5 kBytes
    - SRAM size: 35.9 kBytes
    - deepsleep retention SRAM size: 32.0 kBytes
  * ble_remote
    - Firmware size: 95.5 kBytes
    - SRAM size: 40.4 kBytes
    - deepsleep retention SRAM size: 35.5 kBytes




# V4.0.2.0(PR)

### Version
* SDK version: tc_ble_sdk V4.0.2.0
* Chip Version
  - B85: TLSR825X
  - B87: TLSR827X
  - TC321X (A0)
* Hardware Version
  - B85: C1T139A30_V1_2, C1T139A3_V2_0
  - B87: C1T197A30_V1_1, C1T201A3_V1_0
  - TC321X: C1T357A20_V1_1
* Platform Version
  - tc_platform_sdk V3.1.0
* Toolchain Version
  - TC32 ELF GCC4.3 ( IDE: [Telink IDE](https://wiki.telink-semi.cn/wiki/IDE-and-Tools/IDE-for-TLSR8-Chips/)/ [TelinkIoTStudio_V2024.8](https://wiki.telink-semi.cn/tools_and_sdk/Tools/IoTStudio/TelinkIoTStudio_V2024.8.zip) )

### Note
* All changes up to telink_b85m_ble_sdk V4.0.1.3_Patch0003 are included.

* TC321x has not been fully tested, subsequent iterations will be updated.

* B85m_controller has been removed in this version, and will be added back in the next version.

* Battery Voltage Check is a very important function for mass production. The user must check battery voltage to prevent abnormal writing or erasing Flash at a low voltage.
	
* Flash protection is a critical function for mass production. 
	- Flash protection is enabled by default in SDK. User must enable this function on their final mass-production application.
	- Users should use "Unlock" command in the Telink BDT tool for Flash access during the development and debugging phase.
	- Flash protection demonstration in SDK is a reference design based on sample code. Considering that the user's final application may be different from the sample code, for example, the user's final firmware size is bigger, or the user has a different OTA design, or the user needs to store more data in some other area of Flash, all these differences imply that Flash protection reference design in SDK can not be directly used on user's mass production application without any change. User should refer to sample code, understand the principles and methods, and then change and implement a more appropriate mechanism according to their application if needed.

* Correct some spelling mistakes
	- For example, change OTA_DATA_UNCOMPLETE to OTA_DATA_INCOMPLETE.

### Features
* **Chip**
  - Support TC321X A0
      - Support 1M phy and 2M phy.
      - Support PM, including suspend mode, deepsleep retention mode and deepsleep mode.
      - Support Flash Protection.
      - Support Battery Voltage Check.
      - Support Demo:
          - acl_connection_demo
          - feature_test
          - acl_c1p1_demo
          - acl_peripheral_demo
          - acl_central_demo

* **Application**
	- Add Flash Protection module and sample 
		- Add flash_prot.h/flash_prot.c in vendor/common folder as a common module for all applications.
		- Add Flash protection sample code in project acl_connection_demo/acl_c1p1_demo/acl_central_demo/acl_peripheral_demo. User can refer to the sample code and make sure the Flash protection function	must be enabled on their own application.
		- "app_flash_protection_operation" is a common entrance for all Flash operations (Flash write and erase), Flash locking and unlocking are processed in this function.
		- "blc_appRegisterStackFlashOperationCallback" and "flash_prot_op_cb" are used to process some stack internal Flash operation callback which may need Flash locking and unlocking.
		- The Telink OTA and SMP module already add callbacks related to blc_flashProt to inform the application layer that they need to write/erase Flash. Then, the application layer processes Flash lock and unlock.
		- If users do not use Telink OTAs, they need to refer to this design to add similar callback functions in their own OTA code for upper-layer use.
		- Now only firmware is protected in the sample code. System data and user data are not protected now.
		- IRQ disabling time too long in driver API "flash_write_status", BLE system interrupt is delayed, causing RX data error. 
		- Driver API "flash_write_status" be replaced by "flash_write_status" in flash_prot.c to solve this issue by calling LinkLayer API "blc_ll_write_flash_status".

	- Add tlkapi_debug module to print logs
		- Add tlkapi_debug.h/tlkapi_debug.c in vendor/common folder as a common module for all applications.
		- Add debug.h in stack/ble/debug. Add APIs "blc_debug_enableStackLog", "blc_debug_addStackLog", "blc_debug_removeStackLog" to control the print stack log.
		- Use GPIO simulating UART TX sequence to output data information to PC UART tool, same function with "printf" function in old SDK.
		- API "tlkapi_printf" and "tlkapi_send_string_data" are recommended for usage, with some macro in app_config.h to control log enabling such as "APP_LOG_EN".
		- Only 1M baud rate can be used. When the system clock is 16M/24M, the assembly is used to control the UART TX timing. When the system clock is 32M/48M, the system_timer is used to control the UART TX timing. IRQ disabling and restoring are used in function "uart_putc" to guarantee UART TX byte data integrity is not broken by IRQ. 
		- If the baud rate is too low, IRQ disabling time too long, BLE system interrupt and user interrupt will be affected which may lead to critical error.

* **feature_test**
	- Add feature_privacy_peripheral: Sample code for testing peripheral RPA. This sample code to get peer Central(Master) IDA(identity address) if RPA(resolved private address) is used in packet "CONNECT_IND".
	- Add feature_privacy_central: Sample code for testing Central RPA.
  - Add feature_l2cap_coc: Sample code for testing peripheral L2CAP COC.
  - Add Sample code for SC OOB in feature_smp_security.
  - Add feature_phy_test: Sample code for testing PHY functions.
  - Remove feature_misc.

* **Controller**
  - Add APIs:
    - "blc_ll_setAdvCustomizedChannel" is used to set some other channel to replace primary advertising chn37/38/39 in ADV state.
    - "blc_ll_configLegacyAdvEnableStrategy", which is used to configure leg_adv enabling by API only.
    - "blc_ll_setScanCustomizedChannel" is used to set some other channel to replace primary advertising chn37/38/39 in SCAN state.
    - "blc_ll_configScanEnableStrategy" is used to configure scan enable by API.
    - "blc_ll_isInitiationBusy" is used to check if initiation is busy.
    - "blc_ll_setCreateConnectionRetryNumber" is used to set create connection retry number.
    - "blc_ll_disableConnUpdHighAuthority" is used to disable connection update high authority for central.
    - "blc_ll_getAclLatestRSSI" is used to obtain the latest RSSI of ACL connections.
    - "blc_ll_getAclConnectionInterval" is used to read current ACL connection interval.
    - "blc_ll_getAclConnectionLatency" is used to read current ACL connection latency.
    - "blc_ll_getAclConnectionTimeout" is used to read current ACL connection supervision timeout.
    - "blc_ll_dataLenAutoExgDisable" is used to disable DLE exchange automatically.
    - "blc_ll_customizeConnectionEstablishEvent" is used to customize Connection Establish Event.
    - "blc_ll_removeDeviceFromResolvingList" is used to remove a device from resolving list.
    - "blc_ll_readResolvingListSize" is used to read resolving list size.
    - "blc_ll_setResolvablePrivateAddressTimeout" is used to set the length of time the controller uses a Resolvable Private Address before a new resolvable private address is generated and starts being used.
    - "blc_ll_setPrivacyMode" is used to allow the Host to specify the privacy mode to be used for a given entry on the resolving list.
    - "blc_contr_setBluetoothVersion" is used to set Bluetooth core specification version in controller.

* **L2CAP**	
	- Add Peripheral L2CAP COC feature.
		- Add stack/ble/host/signaling/folder, and add signaling.h in this folder.
		- Add some APIs for this feature.
			- blc_l2cap_registerCocModule is used to register the COC Module.
			- blc_l2cap_disconnectCocChannel is used to disconnect with the COC Channel.
			- blc_l2cap_createLeCreditBasedConnect is used to create LE Credit Based connection.
			- blc_l2cap_createCreditBasedConnect is used to create Credit Based connection.
			- blc_l2cap_sendCocData is used to send COC Data.
		- Add some host events in gap_event.h 
			- GAP_EVT_L2CAP_COC_CONNECT is triggered by the COC connection.
			- GAP_EVT_L2CAP_COC_DISCONNECT is triggered by the COC disconnection.
			- GAP_EVT_L2CAP_COC_RECONFIGURE is triggered by the COC reconfigure.
			- GAP_EVT_L2CAP_COC_RECV_DATA is triggered when receiving COC Data.
			- GAP_EVT_L2CAP_COC_SEND_DATA_FINISH is triggered after COC Data is sent.
			- GAP_EVT_L2CAP_COC_CREATE_CONNECT_FINISH is triggered after the create COC channel command is sent.

  - Add API "blc_l2cap_reg_att_sig_handler", which is used to register the function to process L2CAP SIG CHANNEL packet.

  - Add API "blc_l2cap_SendCommandRejectResponse", which is used to send command reject response in central.

* **SMP**
	- Add Peripheral SC OOB.
		- Add some APIs for this feature.
			- blc_smp_generateScOobData is used to generate SC OOB data.
			- blc_smp_setScOobData is used to set SC OOB data.
		- Add some host events in gap_event.h.
			- GAP_EVT_MASK_SMP_TK_SEND_SC_OOB_DATA is triggered when the peer requests SC OOB.
			- GAP_EVT_MASK_SMP_TK_REQUEST_SC_OOB is triggered when SMP requests SC OOB data.
  
  - Add some APIs:
    - "blc_smp_setLocalIrkGenerateStrategy" is used to set local IRK generating strategy.
    - "blc_smp_triggerMasterManualSmp" is used to trigger central sending Pairing Request.
    - "blc_smp_sendKeypressNotify" is used to send keypress notify during TK input phrase.
    - "blc_smp_cancel_auth" is used to cancel SMP process.
    - "blc_smp_setDevExceedMaxStrategy" is used to configure the bonding strategy.

* **OTA**
  - Add some APIs:
    - "blc_ota_setOtaScheduleIndication_by_pduNum" is used to set resolution of OTA schedule indication by PDU number.
    - "blc_ota_setAttHandleOffset" is used to calculate OTA notify data ATT handle by OTA write data ATT handle.

* **GATT**
  - Add some APIs:
    - "blc_gap_mtuAutoExgDisable" is used to disable MTU exchange automatically.
    - "blc_host_checkHostInitialization" is used to check if any host initialization incorrect.

* **HCI**
  - Add API:
    - "blc_hci_register_user_handler" is used to register HCI user callback function.

* **Others**
	- Add mcu_config.h, including features supported by the MCU.

	- Add ext_calibration.c and ext_calibration.h to support ADC calibration, including flash two-point GPIO calibration, flash single-point GPIO calibration, flash single-point VBAT calibration (supported only by B87) and efuse single-point calibration; supports flash voltage calibration.

	- Add version information function.
		- Add API "blc_get_sdk_version" to get the SDK version.
		- Add the SDK version at the end of the bin file.
		- Add SDK version at the post-build.

### Bug Fixes
* N/A.

### Refactoring
* **Application**
	- add app_common.h/app_common.c to process some common initialization or settings for all application projects.
		- Move SYS_CLK_TYPE/CLOCK_SYS_CLOCK_1S/CLOCK_SYS_CLOCK_1MS/CLOCK_SYS_CLOCK_1US definition from app_config.h to app_common.h. Users now only define CLOCK_SYS_CLOCK_HZ in app_config.h. 
		- add API "blc_app_setDeepsleepRetentionSramSize" in app_common to automatically set deepsleep retention SRAM size for all application projects.
		- add API "blc_app_checkControllerHostInitialization" in app_common to check stack initialization error for the application project.
		- add API "blc_app_isIrkValid" in app_common to check if local or peer IRK is valid, which can be used in the whitelist and resolving list of relevant applications.

  - Battery Check is moved to common, and the application only handles the relevant UI parts.

	- Development board configuration
		- Delete redundant configuration information for LED and Keyboard in app_config.h of each project. Users can select the development board by BOARD_SELECT.
		- Add the folder vendor/common/boards and the following files that define each development board configuration:
			- boards_config.h, C1T139A3.h, C1T139A30.h, C1T197A30.h, C1T201A3.h, C1T357A20.h
  
* **Controller**
  - Add stack/ble/ble_controller/controller.h. Put some controller-relevant enumeration and API declaration in this file.

### BREAKING CHANGES
* **Boot & Link**	
	- Optimize and simplify the implementation of cstartup.S and boot.link.
		- Add cstartup_825x.S. This file is enough for all B85 projects. The SRAM size is automatically set by judging MCU_STARTUP. Previous 825x cstartup files are deleted as below:
			- cstartup_8253.S/cstartup_8253_RET_32K.S/cstartup_8258.S/cstartup_8258_RET_32K.S

		- Add cstartup_827x.S. This file is enough for all B87 projects. The SRAM size is automatically set by judging MCU_STARTUP. Previous 827x cstartup files are deleted as below:
			- cstartup_8238K.S/cstartup_8238_RET_32K.S/cstartup_8278.S/cstartup_8278_RET_32K.S

		- Modify boot.link. This file is enough for all B85/B87 projects. Previous link files are deleted as below:
			- boot_32k_retn.link
			
    - Configure "SRAM_SIZE" for different ICs in the project setting.
		- B85
			- Use new macro MCU_STARTUP_8253/MCU_STARTUP_8258 to configure IC, and MCU_STARTUP_8258 is used by default.
			    - Old macro below is not used anymore: 
				    - MCU_STARTUP_8258_RET_32K, 
				    - MCU_STARTUP_8253_RET_32K, 		
		- B87
			- Use new macro MCU_STARTUP_8238/MCU_STARTUP_8278 to configure IC, and MCU_STARTUP_8278 is used by default.
			    - Old macro below is not used anymore: 
				    - MCU_STARTUP_8278_RET_32K, 
				    - MCU_STARTUP_8238_RET_32K, 

		- Users do not need to be concerned about how to change configurations of different deepsleep retention SRAM size(16K or 32K). It's now processed automatically.
			- "blc_app_setDeepsleepRetentionSramSize" is used to configure deepsleep retention SRAM size automatically.
			- "\_retention_size_" is defined in cstarup.S file, and it is used to automatically calculate the total size of retention SRAM.
			- If "_retention_size" exceeds the maximum value(32K, TC321x support 64K bytes), the compiler will report the error "Error: Retention RAM size overflow." for users to notice this.
			- Add user_config.c in vendor/common, and add "__PM_DEEPSLEEP_RETENTION_ENABLE" in this file for retention SRAM size auto calculating and alarming in boot.link.
			- "__PM_DEEPSLEEP_RETENTION_ENABLE" equals to "PM_DEEPSLEEP_RETENTION_ENABLE" which is configurated by user in app_config.h.

* **Application**
	- BLE Flash information and Calibration
		- Rename blt_common.h/blt_common.c to ble_flash.h/ble_flash.c.
		- Split function "blc_app_loadCustomizedParameters" into two functions "blc_app_loadCustomizedParameters_normal"	and "blc_app_loadCustomizedParameters_deepRetn".
		- The first one is used when the MCU is powered on or wakes up from deepsleep mode. The second one is used when MCU wakes up from deepsleep retention mode.
		- Add API "blc_flash_read_mid_get_vendor_set_capacity" in "blc_readFlashSize_autoConfigCustomFlashSector" to get Flash mid, vendor and capacity information.

* **Driver**
  - Rename drivers/8258 to drivers/B85.
  - Rename drivers/8278 to drivers/B87.

* **BLE General**
	- Add stack/ble/host/host_comp.h, stack/ble/controller/contr_comp.h and stack/ble/ble_comp.h for some API/macro/data structure names in the old SDK compatible with the new SDK.
  - Remove l2cap_signal.h, and use signaling.h instead.

* **Controller**
  - Rename some files.
    - Rename acl_master.h to acl_central.h.
    - Rename acl_slave.h to acl_peripheral.h.
    - Rename resolvlist.h to resolvelist.h.

  - Remove some APIs:
    - blc_ll_resolvListInit
    - ll_resolvingList_delete
    - ll_resolvingList_getSize
    - ll_resolvingList_getPeerResolvableAddr
    - ll_resolvingList_getLocalResolvableAddr
    - ll_resolvingList_setResolvablePrivateAddrTimer
    - ll_resolvingList_setPrivcyMode

  - Move stack/ble/debug.h into stack/ble/debug/debug.h.

* **SMP**
  - Remove API "blc_smp_setBondingInfoIndexUpdateMethod".

* **GATT**
  - Change API "blc_gatt_pushAttHdlValueCfm" to "blc_gatt_pushConfirm"

* **Others**
  - Change the structure of the project. Split it into three independent projects.

### Flash
* **B85**
  - ZB25WD40B
  - ZB25WD80B
  - GD25LD40C/GD25LD40E
  - GD25LD80C/GD25LD80E

* **B87**
  - GD25LD40C/GD25LD40E
  - GD25LD80C/GD25LD80E
  - ZB25WD40B
  - ZB25WD80B

### CodeSize
* **B85**
  * acl_peripheral_demo
    - Firmware size: 81.4 kBytes
    - SRAM size: 31.4 kBytes
    - deepsleep retention SRAM size: 28.3 kBytes
  * acl_central_demo
    - Firmware size: 72.8 kBytes
    - SRAM size: 37.0 kBytes
  * acl_connection_demo
    - Firmware size: 87.3 kBytes
    - SRAM size: 43.0 kBytes
  * acl_c1p1_demo
    - Firmware size: 93.4 kBytes
    - SRAM size: 35.0 kBytes
    - deepsleep retention SRAM size: 31.9 kBytes

* **B87**
  * acl_peripheral_demo
    - Firmware size: 79.4 kBytes
    - SRAM size: 31.7 kBytes
    - deepsleep retention SRAM size: 28.1 kBytes
  * acl_central_demo
    - Firmware size: 71.5 kBytes
    - SRAM size: 37.2 kBytes
  * acl_connection_demo
    - Firmware size: 86.9 kBytes
    - SRAM size: 43.0 kBytes
  * acl_c1p1_demo
    - Firmware size: 91.3 kBytes
    - SRAM size: 35.8 kBytes
    - deepsleep retention SRAM size: 31.7 kBytes

* **TC321X**
  * acl_peripheral_demo
    - Firmware size: 79.3 kBytes
    - SRAM size: 31.5 kBytes
    - deepsleep retention SRAM size: 28.2 kBytes
  * acl_central_demo
    - Firmware size: 71.5 kBytes
    - SRAM size: 37.2 kBytes
  * acl_connection_demo
    - Firmware size: 88.4 kBytes
    - SRAM size: 43.1 kBytes
  * acl_c1p1_demo
    - Firmware size: 93.6 kBytes
    - SRAM size: 35.9 kBytes
    - deepsleep retention SRAM size: 31.9 kBytes


### Version
* SDK 版本: tc_ble_sdk V4.0.2.0
* Chip 版本
  - B85: TLSR825X
  - B87: TLSR827X
  - TC321X (A0)
* Hardware 版本
  - B85: C1T139A30_V1_2, C1T139A3_V2_0
  - B87: C1T197A30_V1_1, C1T201A3_V1_0
  - TC321X: C1T357A20_V1_1
* Platform 版本
  - tc_platform_sdk V3.1.0
* Toolchain 版本
  - TC32 ELF GCC4.3 ( IDE: [Telink IDE](https://wiki.telink-semi.cn/wiki/IDE-and-Tools/IDE-for-TLSR8-Chips/)/ [TelinkIoTStudio_V2024.8](https://wiki.telink-semi.cn/tools_and_sdk/Tools/IoTStudio/TelinkIoTStudio_V2024.8.zip) )

### Note
* telink_b85m_ble_sdk V4.0.1.3_Patch0003之前的所有修改均已包含。

* TC321x尚未进行完整测试，后续将更新迭代版本。

* B85m_controller在当前版本中移除，将在下个版本中重新添加。

* 电池电压检测是量产的重要功能。
	- 用户必须检查电池电压，以防止在低电压下Flash写入或擦除异常。
	
* Flash保护是量产的必要功能。
	- SDK中默认开启Flash保护。用户必须在最终的量产应用中启用此功能。
	- 在开发和调试阶段，用户可以使用Telink BDT工具中的“Unlock”命令进行Flash解锁。
	- SDK中的Flash保护是基于示例代码的参考设计。考虑到用户的最终应用可能与示例代码不同，如用户的最终固件尺寸更大，或者用户有不同的OTA设计，或者用户需要在Flash的其他区域存储更多的数据，这些差异都意味着SDK中的Flash保护参考设计不可能在不做任何更改的情况下直接用于用户的量产应用。用户应参考示例代码，了解原理和方法，然后根据自己的应用更改和实现更适合的机制。

* 纠正一些拼写错误
	- 如修改OTA_DATA_UNCOMPLETE为OTA_DATA_INCOMPLETE。

### Features
* **Chip**
  - 支持TC321X A0；
      - 支持1M phy和2M phy。
      - 支持PM，包括suspend mode，deepsleep retention mode和deepsleep mode.
      - 支持Flash保护。
      - 支持低电检测。
      - 支持以下Demo：
          - acl_connection_demo
          - feature_test
          - acl_c1p1_demo
          - acl_peripheral_demo
          - acl_central_demo

* **Application**
	- 新增Flash Protection模块和示例
		- 在vendor/common文件夹中添加flash_prot.h/flash_prot.c作为所有应用程序的通用模块。
		- 在acl_connection_demo/acl_c1p1_demo/acl_central_demo/acl_peripheral_demo中增加Flash保护示例代码，用户可以参考示例代码，并必须确保Flash保护功能在应用程序上启用。
		- “app_flash_protection_operation”是所有Flash操作(Flash写、擦除)的通用入口，Flash加锁和解锁都在这个函数中进行。
		- “blc_appRegisterStackFlashOperationCallback”和“flash_prot_op_cb”用于处理一些协议栈内部Flash操作的回调，这些回调可能需要Flash加锁和解锁。
			- 协议栈OTA模块已经正确增加blc_flashProt相关回调，告知应用层SMP需要write/erase Flash的操作。应用层需要对应处理Flash lock/unlock。
			- 如果客户不使用Telink OTA，需参考此设计在OTA代码中添加类似的回调函数供上层使用。
		- 现在只有固件在示例代码中受到保护，系统数据和用户数据现在不受保护。
		- 驱动API “flash_write_status”中中断禁用时间过长，BLE系统中断会延迟，导致接收数据错误。将驱动API “flash_write_status”替换为flash_prot.c中的“flash_write_status”，通过调用LinkLayer API “blc_ll_write_flash_status”来解决此问题。

	- 新增tlkapi_debug模块打印日志
		- 在vendor/common文件夹中新增tlkapi_debug.h与tlkapi_debug.c，作为所有应用程序的通用模块。
		- 在stack/ble/debug文件夹中新增debug.h，新增API“blc_debug_enableStackLog”，“blc_debug_addStackLog”，blc_debug_removeStackLog”控制协议栈log打印。
		- 使用GPIO模拟UART TX时序将打印信息输出，功能与旧版SDK中的“printf”功能相同。
		- 建议使用API "tlkapi_printf"和"tlkapi_send_string_data"，并在app_config.h中使用一些宏来控制日志启用，例如"APP_LOG_EN"。
		- 只支持1M波特率，系统时钟为16M/24M时通过汇编指令控制UART TX时序，系统时钟为32M/48M时通过system_timer控制UART TX时序。IRQ禁用和恢复在函数“uart_put”中使用，以保证UART TX字节数据的完整性不被IRQ破坏。如果波特率过低，IRQ禁用时间过长，会影响BLE系统中断或者用户中断，可能导致严重错误。

* **Feature Test**
	- 新增feature_privacy_peripheral：测试peripheral RPA解析的示例代码。如果在CONNECT_IND包中使用RPA(Resolved Private Address)，该示例代码可通过对端设备的IDA解析。
	- 新增feature_privacy_central：测试Central RPA解析的示例代码。
  - 新增feature_l2cap_coc：Peripheral端L2CAP COC的示例代码。
	- 新增feature_smp_security：SC OOB的示例代码。
	- 新增feature_phy_test：PHY功能的测试代码。
	- 移除feature_misc。

* **Controller**
  - 新增API：
    - “blc_ll_setAdvCustomizedChannel”用于在ADV状态下设置其他channel来代替主channel 37/38/39。
    - “blc_ll_configLegacyAdvEnableStrategy”用于配置legacy ADV仅通过API启用。
    - “blc_ll_setScanCustomizedChannel”用于在SCAN状态下设置其他channel来代替主channel 37/38/39。
    - “blc_ll_configScanEnableStrategy”用于配置scan通过API启用。
    - “blc_ll_isInitiationBusy”用于检查是否初始化处于busy状态。
    - “blc_ll_setCreateConnectionRetryNumber”用于设置创建连接重试次数。
    - “blc_ll_disableConnUpdHighAuthority”用于禁用连接参数更新central的高级权限。
    - “blc_ll_getAclLatestRSSI”用于获取ACL连接的最新RSSI。
    - “blc_ll_getAclConnectionInterval”用于读取当前ACL连接的时间间隔。
    - “blc_ll_getAclConnectionLatency”用于读取当前ACL连接的latency。
    - “blc_ll_getAclConnectionTimeout”用于读取当前ACL连接的超时时间。
    - “blc_ll_dataLenAutoExgDisable”用于禁用DLE的自动交换。
    - “blc_ll_customizeConnectionEstablishEvent”用于自定义连接建立事件。
    - “blc_ll_removeDeviceFromResolvingList”用于从解析列表中删除设备。
    - “blc_ll_readResolvingListSize”用于读取解析列表大小。
    - “blc_ll_setResolvablePrivateAddressTimeout”用于设置controller使用“可解析私有地址”的时间，系统会生成新的可解析私有地址并开始使用。
    - “blc_ll_setPrivacyMode”用于允许Host指定要用于解析列表中给定条目的隐私模式。
    - “blc_contr_setBluetoothVersion”用于在controller中设置蓝牙版本。

* **L2CAP**	
	- 支持Peripheral L2CAP COC
	- 新增文件夹stack/ble/host/signaling，并在该文件夹中新增signaling.h.
		- 新增如下API：
			- blc_l2cap_registerCocModule用于注册COC模块。
			- blc_l2cap_disconnectCocChannel用于对COC通道断开连接。
			- blc_l2cap_createLeCreditBasedConnect用于建立基于LE credit的连接。
			- blc_l2cap_createCreditBasedConnect用于建立基于credit的连接。
			- blc_l2cap_sendCocData用于发送COC数据。
		- gap_event.h中新增以下host event：
			- GAP_EVT_L2CAP_COC_CONNECT 在COC连接时触发。
			- GAP_EVT_L2CAP_COC_DISCONNECT 在COC断连时触发。
			- GAP_EVT_L2CAP_COC_RECONFIGURE 在COC连接通道参数更新时触发。
			- GAP_EVT_L2CAP_COC_RECV_DATA 在COC通道接收到新数据时触发。
			- GAP_EVT_L2CAP_COC_SEND_DATA_FINISH 在COC通道数据发送完成时触发。
			- GAP_EVT_L2CAP_COC_CREATE_CONNECT_FINISH 在创建COC通道指令发送成功时触发。
  
  - 添加API “blc_l2cap_reg_att_sig_handler”用于注册处理L2CAP SIG CHANNEL报文。

  - 添加API “blc_l2cap_SendCommandRejectResponse”用于在central中发送命令拒绝响应。

* **SMP**
	- 支持Peripheral SC OOB
		- 新增如下API：
			- blc_smp_generateScOobData用于生成SC OOB数据
			- blc_smp_setScOobData用于设置SC OOB数据
		- 新增如下Host event及对应参数结构体：
			- GAP_EVT_MASK_SMP_TK_SEND_SC_OOB_DATA 在对端请求SC OOB时触发。
			- GAP_EVT_MASK_SMP_TK_REQUEST_SC_OOB 在SMP请求SC OOB数据时触发。

  - 新增如下API：
    - “blc_smp_setLocalIrkGenerateStrategy”用于设置本地IRK生成策略。
    - “blc_smp_triggerMasterManualSmp”用于触发central发送配对请求。
    - “blc_smp_sendKeypressNotify”用于在TK输入期间发送按键通知。
    - “blc_smp_cancel_auth”用于取消SMP进程。
    - “blc_smp_setDevExceedMaxStrategy”用于配置bonding策略。

* **OTA**
  - 新增如下API：
    - “blc_ota_setOtaScheduleIndication_by_pduNum”用于按PDU编号设置OTA调度指示的分辨率。
    - “blc_ota_setAttHandleOffset”通过OTA写入数据ATT句柄计算OTA通知数据ATT句柄。

* **GATT**
  - 新增如下API：
    - “blc_gap_mtuAutoExgDisable”用于自动关闭MTU交换功能。
    - “blc_host_checkHostInitialization”用于检查是否有host初始化错误。

* **HCI**
  - 新增如下API：
    - “blc_hci_register_user_handler”用于注册HCI用户回调功能。

* **Others**
	- 新增mcu_config.h，包含MCU对应的功能支持。

	- 新增ext_calibration.c和ext_calibration.h，支持ADC校准，包括flash两点GPIO校准，flash单点GPIO校准，flash单点VBAT校准（只有B87支持）和efuse单点校准；支持flash电压值校准。

	- 新增版本信息功能
		- 增加API “blc_get_sdk_version”获取SDK版本。
		- 在bin文件的末尾添加SDK版本，在common文件夹下新增sdk_version.c和sdk_version.h。
		- 在编译后显示SDK版本。

### Bug Fixes
* N/A.

### Refactoring
* **Application**
	- 添加app_common.h/app_common.c，用于处理所有应用项目的一些通用功能。
		- 将SYS_CLK_TYPE/CLOCK_SYS_CLOCK_1S/CLOCK_SYS_CLOCK_1MS/CLOCK_SYS_CLOCK_1US定义从app_config.h移至app_common.h。用户只需在app_config.h中定义CLOCK_SYS_CLOCK_HZ。
		- 在app_common中增加API “blc_app_setDeepsleepRetentionSramSize”，自动设置所有应用项目的Deepsleep Retention保留SRAM大小。
		- 在app_common中增加API "blc_app_checkControllerHostInitialization"，用于检查应用项目的协议栈初始化错误。
		- 在app_common中增加API "blc_app_isIrkValid"来检查本地或对端IRK是否有效，可用于白名单和地址解析相关的应用。

  - Battery Check移动到common下，应用只处理UI相关的部分。 

	- 开发板选择
		- 删除每个工程app_config.h里的LED、Keyboard的冗余配置信息，用户可以通过定义BOARD_SELECT来选择开发板
		- 新增vendor/common/boards文件夹和以下定义各个硬件配置的文件：
			- boards_config.h、C1T139A3.h、C1T139A30.h、C1T197A30.h、C1T201A3.h、C1T357A20.h

* **Controller**
  - 新增stack/ble/ble_controller/controller.h。在这个文件中放入一些Controller相关的枚举和API声明。

### BREAKING CHANGES
* **Boot & Link**	
	- 优化cstartup. S和boot.link的实现。
	- 添加cstartup_825x.S，这个文件适用于所有B85工程，SRAM大小通过判断MCU_STARTUP自动设置。以下旧版cstartup文件移除：
		- cstartup_8253.S/cstartup_8253_RET_32K.S/cstartup_8258.S/cstartup_8258_RET_32K.S
	- 添加cstartup_827x.S，这个文件适用于所有B87工程，SRAM大小通过判断MCU_STARTUP自动设置。以下旧版cstartup文件移除：
		- cstartup_8238K.S/cstartup_8238_RET_32K.S/cstartup_8278.S/cstartup_8278_RET_32K.S
	- 添加boot.link，这个文件适用于所有B85/B87工程。以下旧版link文件移除：
		- boot_32k_retn.link

	- 根据不同芯片，在project setting中配置"SRAM_SIZE"
		- B85
			- 使用新的宏 MCU_STARTUP_8251/MCU_STARTUP_8253/MCU_STARTUP_8258 来配置芯片, 默认配置为 MCU_STARTUP_8258
			- 以下这些旧的宏不再使用: 
				- MCU_STARTUP_8258_RET_32K, 
				- MCU_STARTUP_8253_RET_32K
		- B87
			- 使用新的宏 MCU_STARTUP_8271/MCU_STARTUP_8238/MCU_STARTUP_8278 来配置芯片, 默认配置为 MCU_STARTUP_8278
			- 以下这些旧的宏不再使用: 
				- MCU_STARTUP_8278_RET_32K, 
				- MCU_STARTUP_8238_RET_32K, 
	- 自动配置deepsleep retention SRAM大小(16K或32K)，用户无需关注。
		- "blc_app_setDeepsleepRetentionSramSize"用来自动配置deepsleep retention SRAM大小。
		- "\_retention_size_"在cstarup.S中定义，用于自动计算retention SRAM大小。
		- 如果“_retention_size_”超过最大值32K字节（TC321x为64K字节），编译器将报告错误"Error: Retention RAM size overflow."，以便用户注意到这一点。
		- 在vendor/common中添加user_config.c，在此文件中添加宏"__PM_DEEPSLEEP_RETENTION_ENABLE"，用于在boot.link中自动计算和报警retention SRAM size。
		- "__PM_DEEPSLEEP_RETENTION_ENABLE"等于用户在app_config.h中配置的"PM_DEEPSLEEP_RETENTTION_ENABLE"。

* **Application**
	- 调整BLE Flash配置和校准
		- 将blt_common.h/blt_common.c重命名为ble_flash.h/ble_flash.c。
		- 将函数"blc_app_loadCustomizedParameters"拆分为两个函数"blc_app_loadCustomizedParameters_normal"和"blc_app_loadCustomizedParameters_deepRetn"。第一个是在MCU上电或从deepsleep模式唤醒时使用，第二个是当MCU从deepsleep retention模式唤醒时使用的。
		- 添加API “blc_flash_read_mid_get_vendor_set_capacity”以获取Flash mid、供应商和容量信息。

* **Driver**
  - 将drivers/8258重命名为drivers/B85。
  - 将drivers/8278重命名为drivers/B87。

* **BLE General**
	- 新增stack/ble/host/host_comp.h、stack/ble/controller/contr_comp.h和stack/ble/ble_comp.h，用于新版本SDK兼容旧版本SDK中一些API/宏/结构体。
  - 移除l2cap_signal.h，使用signaling.h。

* **Controller**
  - 重命名文件夹
    - 将acl_master.h重命名为acl_central.h。
    - 将acl_slave.h重命名为acl_peripheral.h。
    - 将resolvlist.h重命名为resolvelist.h。

  - 移除以下API：
    - blc_ll_resolvListInit
    - ll_resolvingList_delete
    - ll_resolvingList_getSize
    - ll_resolvingList_getPeerResolvableAddr
    - ll_resolvingList_getLocalResolvableAddr
    - ll_resolvingList_setResolvablePrivateAddrTimer
    - ll_resolvingList_setPrivcyMode

* **SMP**
  - 移除API “blc_smp_setBondingInfoIndexUpdateMethod”。

* **GATT**
  - 修改API “blc_gatt_pushAttHdlValueCfm”为“blc_gatt_pushConfirm”。

* **Others** 
  - 修改工程结构，将其分成三个独立的工程。

### Flash
* **B85**
  - ZB25WD40B
  - ZB25WD80B
  - GD25LD40C/GD25LD40E
  - GD25LD80C/GD25LD80E

* **B87**
  - GD25LD40C/GD25LD40E
  - GD25LD80C/GD25LD80E
  - ZB25WD40B
  - ZB25WD80B

### CodeSize
* **B85**
  * acl_peripheral_demo
    - Firmware size: 81.4 kBytes
    - SRAM size: 31.4 kBytes
    - deepsleep retention SRAM size: 28.3 kBytes
  * acl_central_demo
    - Firmware size: 72.8 kBytes
    - SRAM size: 37.0 kBytes
  * acl_connection_demo
    - Firmware size: 87.3 kBytes
    - SRAM size: 43.0 kBytes
  * acl_c1p1_demo
    - Firmware size: 93.4 kBytes
    - SRAM size: 35.0 kBytes
    - deepsleep retention SRAM size: 31.9 kBytes

* **B87**
  * acl_peripheral_demo
    - Firmware size: 79.4 kBytes
    - SRAM size: 31.7 kBytes
    - deepsleep retention SRAM size: 28.1 kBytes
  * acl_central_demo
    - Firmware size: 71.5 kBytes
    - SRAM size: 37.2 kBytes
  * acl_connection_demo
    - Firmware size: 86.9 kBytes
    - SRAM size: 43.0 kBytes
  * acl_c1p1_demo
    - Firmware size: 91.3 kBytes
    - SRAM size: 35.8 kBytes
    - deepsleep retention SRAM size: 31.7 kBytes

* **TC321X**
  * acl_peripheral_demo
    - Firmware size: 79.3 kBytes
    - SRAM size: 31.5 kBytes
    - deepsleep retention SRAM size: 28.2 kBytes
  * acl_central_demo
    - Firmware size: 71.5 kBytes
    - SRAM size: 37.2 kBytes
  * acl_connection_demo
    - Firmware size: 88.4 kBytes
    - SRAM size: 43.1 kBytes
  * acl_c1p1_demo
    - Firmware size: 93.6 kBytes
    - SRAM size: 35.9 kBytes
    - deepsleep retention SRAM size: 31.9 kBytes



## V4.0.1.3


### Features
* SDK version：telink_b85m_ble_sdk_V4.0.1.3
* Normalizes the naming of content related to private schemas.


### BREAKING CHANGES
* N/A.


### Features
* SDK 版本：telink_b85m_ble_sdk_V4.0.1.3
* 规范化与私有模式相关内容的命名

### BREAKING CHANGES
* N/A.



## V4.0.1.2_Patch_0003

### Features
* Support 8238.

### Bug Fixes
* Fixed disconnection when there is long user task in main loop.
* Fixed connection failure when jumping over first packet after master's Connect Ind.
* Fixed "MIC Fail" disconnection due to AES reentrancy.
* Release blc_ll_register_user_irq_handler_cb() API to solve the data loss problem of hardware interfaces (eg. UART) in Adv status.
* Fixed that Slave will still send the Security Request, thought SMP is disabled. 

### BREAKING CHANGES
  - N/A

 ### Features
* 支持8238。


### Bug Fixes
* 修复mainloop用户任务长时间阻塞，导致连接断开。
* 修复Slave在收到Connect Ind之后没有收到第一个包的情况下产生断连。
* 修复AES重入导致的 MIC Fail 断连。
* 释放blc_ll_register_user_irq_handler_cb api接口，解决在广播态下存在的硬件接口（如UART等）数据丢失问题。
* 修复SMP关闭的情况下，Slave仍然会发送Security Request。

### BREAKING CHANGES
  - N/A



## V4.0.1.2_Patch_0002

### Features
* Add API blc_ll_checkBleTaskIsIdle() to get BLE task idle status.
* Optimize Adv validation timing after disabled and enabled Adv.
* Add API blc_ll_continue_adv_after_scan_req() to set continuing advertising on other channels after receiving scan request.
* Add API blc_ll_register_user_irq_handler_cb() to solve the problem of hardware interface (eg. UART) data miss under Adv status.


### Bug Fixes
* Fix abnormal phenomenon when there is no stack task in some cases.
* Fix the problem of disconnection after receiving Connection Indication/Connection Update in some cases.


### BREAKING CHANGES
  - N/A


 ### Features
* 增加blc_ll_checkBleTaskIsIdle api接口，获取底层蓝牙任务是否处于Idle状态。
* 优化enable或disable广播生效时间。
* 增加blc_ll_continue_adv_after_scan_req api接口，用于设置在收到Scan Req之后，继续在其他通道进行广播。
* 增加blc_ll_register_user_irq_handler_cb api接口，解决在广播态下存在的硬件接口（如UART等）数据丢失问题。


### Bug Fixes
* 修复修复协议栈没有任务时程序可能运行异常的Bug。
* 修复在create Connection /connection parameter update时候可能出现收不到包的现象，导致断连问题。


### BREAKING CHANGES
  - N/A



## V4.0.1.2_Patch_0001

### Bug Fixes
* When MTU>23, data crosstalk happens occassionally if several connections' L2CAP packets consist of start fragment and continuation fragments. A connection's continuation fragment may reassemble to another connection's start fragment.

### BREAKING CHANGES
  - N/A


### Bug Fixes
* 当MTU>23时，l2cap packet如果由start fragment和continuation fragment组成，底层拼包有概率出现continuation fragment和不属于自己的start fragment组成一个l2cap包的情况，即产生串扰。

### BREAKING CHANGES
  - N/A



## V4.0.1.2

### Notes
* Customers must confirm flash size in app_config.h

### Features
* SDK version：telink_b85m_ble_sdk_V4.0.1.2
* This version sdk support 8253/8258/8273/8278 chip.
* Optimize the process of channel map/phy/connection parameter update.
* Clean application code to make user feel better to use, such as using MACRO to calulate related buffer size automatically.
* Add some APIs according to users' feedback.
  +  Long sleep API.
  +  RSSI get API.
  +  OTA max timeout prolonged to 1000s from 250s.

### Bug Fixes
  +  Connection parameter update abnormally under PM.
  +  Inaccurate T_IFS in CONNECT_IND, SCAN_RSP, AUX_CONNECT_REQ.
  +  Long run time of software timer callback affects timing logic.

### BREAKING CHANGES
  - N/A



### Notes
* 用户必须要在app_config.h中确认flash size与当前所用芯片相符。

### Features
* SDK 版本：telink_b85m_ble_sdk_V4.0.1.2
* 支持8253/8258/8273/8278。
* 优化Channel map/PHY/Connection parameter更新流程。
* 清理优化应用层代码，提高用户友好性，比如用宏自动计算相关的buffer大小。
* 根据用户反馈，增加了如下API。
  +  长休眠。
  +  获取RSSI。
  +  OTA超时设置上限从250s调整到1000s。

### Bug Fixes
  +  连接参数在PM下更新异常。
  +  CONNECT_IND, SCAN_RSP, AUX_CONNECT_REQ的T_IFS时间不准。
  +  软件定时器回调运行太长影响时序逻辑错误。

### BREAKING CHANGES
  - N/A






## V4.0.1.1-Beta

### Features
* SDK version：telink_b85m_ble_sdk_V4.0.1.1-Beta
* This version sdk support 8253/8258/8273/8278 chip.
* Release relevant m4s4.a/m1s1.a/m0s4.a that cost different ram size.
* Support maximum 4 master and 4 slave connections simultaneous.
* Support low power management(b85m_slave and b85m_m1s1 support deepsleep retention mode).
* Support Extended Advertising/Extended Scan/Periodic Advertising/Periodic Scan.
* Support core version 5.0.
* Demo illustration.
  +  4 master and 4 slave demo: b85m_demo
  +  1 master and 1 slave demo: b85m_m1s1
  +  master demo: b85m_master_dongle
  +  slave demo: b85m_slave
  +  controller demo: b85m_controller
  +  feature demo: b85m_feature

### BREAKING CHANGES
  - N/A



### Features
* SDK 版本：telink_b85m_ble_sdk_V4.0.1.1-Beta
* 支持8253/8258/8273/8278。
* 提供m4s4.a/m1s1.a/m0s4.a，不同的库消耗的ram大小不同。
* 支持最多4个master和4个slave同时连接。
* 支持低功耗管理（b85m_slave和b85m_m1s1支持deepsleep retention mode）。
* 支持扩展广播、扩展扫描、周期性广播及扫描。
* 支持core 5.0版本。
* Demo 描述.
  +  4 master and 4 slave demo: b85m_demo
  +  1 master and 1 slave demo: b85m_m1s1
  +  master demo: b85m_master_dongle
  +  slave demo: b85m_slave
  +  controller demo: b85m_controller
  +  feature demo: b85m_feature

### BREAKING CHANGES
  - N/A






## V4.0.0

### Features
* SDK version: telink_b85m_ble_sdk_alpha_v4.0.0.
* This version sdk support 825x/827x chip.
* Support connect slave(maximum 4) and master(maximum 4) simultaneously without low power manage.
* Support 1M/2M/Coded PHY.
* Support Extended Advertising.
* Support CSA#2.
* HCI(controller) Support H4 and H5(3-wire) two transmission protocols. 
* Demo illustration.
  +  master and slave demo:b85m_demo 
  +  controller demo:b85m_controller
  +  feature demo：b85m_feature
  +  only master demo：b85m_master_dongle 

### BREAKING CHANGES
* N/A



### Features
* SDK 版本：telink_b85m_ble_sdk_alpha_v4.0.0。
* 该版本支持825x、827x两种芯片。
* 同时支持4个master和4个slave连接。
* 支持1M/2M/Coded PHY。
* 支持扩展广播。
* 支持跳频算法2。
* controller支持H4/H5（3-wire）两种传输协议。
* Demo illustration.
  +  master and slave demo: b85m_demo 
  +  controller demo: b85m_controller
  +  feature demo：b85m_feature
  +  only master demo：b85m_master_dongle 

### BREAKING CHANGES
* N/A
