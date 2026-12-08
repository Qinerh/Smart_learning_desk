# 智能学习桌（Smart Learning Desk）

一套面向家庭学习场景的智能书桌原型：以 **STM32F407** 为主控，集成 **自动调光护眼灯、坐姿与环境监测、离线语音交互、触摸屏人机界面、多自由度机械臂**，并通过串口与 **舞蹈机器人 / 天问语音模块** 联动，配合 Web 端监视界面完成状态可视化与调试。

> 本仓库只收录**工程源码与组态工程**（不含演示视频、器件资料、编译产物、预编译第三方库与图片/音频素材）。详见文末「仓库裁剪说明」。

---

## 1. 功能概览

| 模块 | 已实现 | 说明 |
| --- | --- | --- |
| 光照自适应 | ✅ | BH1750 采集照度，PID 闭环调节 LED 电源输出电压（17.5–19.0 V） |
| 色温切换 | ✅ | 双继电器组合切换 冷 / 暖 / 混合 三种色温 |
| 手动调光 | ✅ | 板载按键短按开关灯、长按切色温、另两键 0.1 V 步进调压 |
| 离线语音 | ✅ | 天问语音模块经 USART2 下发单字节命令：开关灯、亮度±、色温、自动模式 |
| 坐姿检测 | ✅ | MPU6050 输出俯仰/横滚角，经串口屏显示并在超限时提醒（阈值见固件） |
| 学习计时 | ✅ | 屏幕设定学习时长，倒计时结束后触发结束流程 |
| 触摸屏 UI | ✅ | 圣合泰 7 寸 1024×600 组态屏，UART4 自定义帧协议刷新数据 |
| 机械臂 | ✅ | 三路 50 Hz PWM 舵机（底座 / 中间 / 夹爪），支持语音与界面控制 |
| 舞蹈机器人 | ✅ | STM32F103 + 天问语音，动作指令与棋类/游戏模式 |
| Web 监视 | ✅ | Web Serial + Tailwind 单页，实时解析照度、LED 状态、运行时长、俯仰角 |
| 视觉识别 | 🚧 | K210 目前仅摄像头取流例程，CNN 学习状态识别为后续工作 |
| 无线/光电/桌面整理检测 | 🚧 | 研制报告中的规划项，尚未在代码中落地 |

---

## 2. 系统架构

```mermaid
flowchart LR
    subgraph 感知
        BH[BH1750 光照<br/>PE5/PE6 软件I2C]
        MPU[MPU6050 姿态<br/>PE0/PE1 软件I2C]
        KEY[按键 BKEY0/1/2]
        VOICE[天问语音模块<br/>USART2 9600]
        IR[红外接收<br/>EXTI0]
    end
    MCU[STM32F407<br/>FreeRTOS]
    subgraph 执行
        PSU[可调LED电源<br/>USART1 9600]
        RELAY[继电器 色温]
        SERVO[三轴舵机<br/>TIM2 PWM 50Hz]
        HMI[串口屏<br/>UART4 115200]
        ROBOT[舞蹈机器人<br/>STM32F103]
    end
    BH --> MCU
    MPU --> MCU
    KEY --> MCU
    VOICE --> MCU
    IR --> MCU
    MCU --> PSU
    MCU --> RELAY
    MCU --> SERVO
    MCU --> HMI
    MCU -.USART3/UART5.-> ROBOT
    HMI -. 数据帧 .-> WEB[Web 监视页面]
```

主控软件采用 **FreeRTOS + STM32 HAL**，把时基轮询、语音、自动调光拆成独立任务，传感器采样按固定周期在后台任务中调度。

---

## 3. 仓库结构

```
.
├── README.md
├── 代码/
│   ├── F407本地主控代码/          # 主控固件（4 个迭代版本，CubeMX + Keil MDK）
│   │   ├── smart_bk1_20251108/    # 点亮 LED、按键、红外
│   │   ├── smart_bk2_25251109/    # 增加 BH1750、语音
│   │   ├── smart_bk3_20251111/    # 增加 RTC、MPU6050、串口屏
│   │   └── smart_bk3_20251113/    # 最终版：FreeRTOS + 机械臂 + PID 调光
│   │       ├── Core/              # main.c / freertos.c / 外设初始化
│   │       ├── Hardware/          # 各传感器与执行器驱动
│   │       ├── Software/          # 软件 I2C、LED PID
│   │       ├── Middlewares/       # FreeRTOS
│   │       ├── smart.ioc          # CubeMX 工程配置
│   │       └── MDK-ARM/           # Keil 工程（smart.uvprojx）
│   ├── 界面/                      # Web 串口监视页面（HTML/CSS/JS）
│   ├── 串口屏/                    # 圣合泰组态工程（.cfprj / .tft）
│   ├── 舞蹈机器人/                # STM32F103 机器人固件 + 天问语音工程
│   └── K210/                      # MaixPy 摄像头例程（视觉原型）
├── 文档/                          # 研制报告（本地保留，未入库）
├── 资料/                          # 器件手册与规格书（未入库）
└── 视频/                          # 演示视频（未入库）
```

---

## 4. 硬件设计要点

| 功能 | 外设/引脚 | 说明 |
| --- | --- | --- |
| 主控 | STM32F407 | HSE 8 MHz，PLL 至 168 MHz，LSE + RTC |
| 护眼灯电源 | USART1（PA9/PA10，9600） | 可调恒压电源，`:wuXXYY` 设压、`:wo1/0` 开关 |
| 色温 | PC0 / PC1 继电器 | 低电平有效，冷/暖/混合三态 |
| 光照 | BH1750 @ PE5(SCL)/PE6(SDA) | 软件 I2C，0x46/0x47，H2 高分辨率模式 |
| 姿态 | MPU6050 @ PE0(SCL)/PE1(SDA) | 软件 I2C，60 ms 采样一次 |
| 按键 | PE4 / PE3 / PE2 | 上拉输入，低有效 |
| 语音 | USART2（9600） | 接收天问模块命令字节 |
| 串口屏 | UART4（PC10/PC11，115200） | 自定义帧，见 §5.4 |
| 舵机 | TIM2 CH1/2/3（PA5/PA3/PA2） | 50 Hz，0.5–2.5 ms → 0–180° |
| 红外 | PF0（EXTI0）+ TIM6 | NEC 解码 |
| 调试 | USART3（PB10/PB11，115200） | printf 日志 |

> 注意：USART2 的 PA2/PA3 与舵机 PWM 复用同一组引脚，最终版通过分时/配置取舍使用，复刻时请按实际接线核对。

---

## 5. 主控固件实现

### 5.1 启动与外设

`Core/Src/main.c` 完成时钟、GPIO、USART1/2/3/4/5、TIM2/TIM6、RTC、I2C 的初始化，随后 `LED_init()`、`Voice_Init()` 建立默认状态（灯关、17.5 V、冷色温），最后启动 FreeRTOS 调度器。`MX_*_Init()` 由 CubeMX 生成，引脚与时钟配置集中在 `smart.ioc`。

### 5.2 FreeRTOS 任务划分（最终版）

| 任务 | 栈（字） | 优先级 | 周期 | 职责 |
| --- | --- | --- | --- | --- |
| `idleTask` | 128 | Normal | 1 ms | 空闲任务 |
| `houtaiTask` | 256 | Realtime7 | 1 ms tick | 200 ms 翻转运行指示灯；10 ms 读 BH1750；60 ms 读 MPU6050；1000 ms 读 RTC |
| `VoiceTask` | 256 | Realtime5 | 事件驱动 | 解析语音命令并分发到灯控/模式切换 |
| `AutoledTask` | 256 | Realtime5 | 20 ms | 自动调光 PID 计算与输出，默认挂起，语音开启后恢复 |

### 5.3 LED 调光与色温

- **设压**：`LED_power_vol_set(float v)` 限幅到 `[17.5, 19.0] V`，格式化为 `:wuXXYY\r\n`（如 18.50 V → `:wu1850`）。
- **开关**：`LED_power_vol_ctl()` 发送 `:wo1\r\n` / `:wo0\r\n`。
- **查询**：`SendVoltageCmd()` 发送 `:ru\r\n` 读取电源状态。
- **色温**：`LED_tone_set()` 控制两路继电器——冷：`RELAY1=1, RELAY2=0`；暖：`0/1`；混合：`0/0`。
- **PID**：`Software/src/LED_PID.c`，参数 `Kp=0.02, Ki=0.005, Kd=0.01`，积分限幅 ±5，输出限幅 17.5–19.0 V；目标照度 `INITTARGET_LUX`，反馈取 BH1750 读数（`gzqd/2.0` 换算）。

### 5.4 串口屏通信协议

屏幕为圣合泰 1024×600 组态屏，主控按控件 ID 写值，帧格式：

```
AA | CMD_H CMD_L | PAGE_H PAGE_L | CTRL_H CTRL_L | DATA... | CC 33 C3 3C
```

- 命令字：`WRITE_TEXT_CMD = 0xB110`
- 页面：`PAGE1_ID = 0x0034`
- 控件：`0x1010` 运行时间、`0x1020` 学习设定时间、`0x1030` 学习剩余时间
- 发送函数：`To_screen_send_data(pageid, kjid, cmd, data, datalen)`（`Hardware/src/Serial_screen.c`）

### 5.5 语音命令

天问语音模块通过 USART2 输出单字节命令，`Voice.c` 的中断回调将其映射为枚举，`VoiceTask` 再执行动作：

| 命令 | 动作 |
| --- | --- |
| `0x01` / `0x02` | 开灯 / 关灯 |
| `0x03` / `0x04` | 亮度 +0.1 V / −0.1 V |
| `0x05` / `0x06` / `0x07` | 暖光 / 冷光 / 混合光 |
| `0x08` / `0x09` | 开启 / 关闭自动调光模式 |

### 5.6 按键与红外

`Key_scan()` 做 20 ms 消抖：BKEY1 短按切换开关灯、长按切换冷暖；BKEY0/BKEY2 调整亮度。红外使用 TIM6 计时 + EXTI 下降沿，按 NEC 协议解析 4 字节地址/命令，最终映射为同一套灯控接口。

### 5.7 机械臂

`Hardware/src/Robotarm.c` 用 TIM2 产生 50 Hz PWM（PSC=83，ARR=19999），`Servo_angle_set()` 将 0–180° 映射为 0.5–2.5 ms 脉宽；上电时三轴归中 90°，并以 1 s 间隔逐个使能，避免同时启动造成电流冲击。

---

## 6. 触摸屏人机界面（组态工程）

`代码/串口屏/` 下为圣合泰上位机工程（`Project_1024_600_Demo.cfprj`，DeviceType=5，1024×600，启动页 52），包含：

- `Pic0.tft`：主界面组态（灯控、照度、坐姿、学习计时）
- `cficon/`：界面图标资源
- 两个版本工程分别对应不同版式迭代

重新生成时用圣合泰组态软件打开 `.cfprj` 即可；屏幕固件由工程编译下载，主控只负责按 §5.4 协议刷新控件。

---

## 7. Web 监视界面

`代码/界面/led-monitor4.html` 为最终版单页应用（Tailwind CDN + FontAwesome），通过 **Web Serial API** 连接主控（Chrome/Edge 89+，需 HTTPS 或 localhost）：

- 串口按 `end\n` 分帧，帧内按 `dataname:data` 解析；
- 支持字段：

| 字段 | 含义 | 范围 |
| --- | --- | --- |
| `gzqd` | 光照强度 | 0–65535 lx |
| `LEDstatus` | 灯状态 | 1/0 |
| `Runtime` | 运行时长 | 0–65535 s |
| `mpu6050pitch` | 俯仰角 | 浮点度 |
| `studysettimer` | 学习设定时长 | 秒 |
| `startstudy` / `endstudy` | 开始/结束学习 | — |

本地预览：

```bash
cd 代码/界面
python -m http.server 8000
# 浏览器打开 http://localhost:8000/led-monitor4.html
```

`led-monitor.html` ~ `led-monitor3.html` 保留为界面迭代历史。

---

## 8. 舞蹈机器人 + 天问语音

- **机器人固件**：`代码/舞蹈机器人/舞蹈机器人/Keil5/`（STM32F103，Keil5 工程 `LED.uvprojx`）。`USER/main.c` 依据 `Sign` 状态机执行前进/后退/转向/横移/握手/踢腿/跳舞/游戏/舵机校准等动作，并在 OLED/数码管上显示电量与状态。
- **语音链路**：`HARDWARE/Tianwen/tianwen.c` 从 USART2（115200）接收天问模块单字节命令：
  - `0x62–0x6B` 运动与握手，`0x6E/0x6F` 游戏开始/再来一局；
  - `0x31–0x39` 棋类落子位置；
  - `0x71–0x7A` 舵机校准。
- **语音工程**：`天问语音源码/` 保存天问平台工程配置（`.hd`）与命令词表；语音合成音频与 ASR 模型文件未入库。

---

## 9. K210 视觉（原型）

`代码/K210/Camera.py` 为 MaixPy 摄像头取流示例：初始化 RGB565/QVGA 传感器、LCD 直显并打印帧率，用于验证视觉硬件链路。**离线 CNN 学习状态识别尚未实现**，是后续迭代方向（采集数据集 → 训练轻量分类网络 → 部署 kmodel → 串口上报状态）。

---

## 10. 编译与运行

### 主控固件（Keil MDK）

1. 安装 Keil MDK5（ARM Compiler 5/6）与 STM32F4 器件包；
2. 因仓库裁剪了 `Drivers/`（ST 官方 HAL/CMSIS），请用 STM32CubeMX 打开 `smart.ioc` 重新生成 `Drivers/`，或从本地 STM32CubeF4 仓库复制对应版本；
3. 打开 `MDK-ARM/smart.uvprojx`，确认器件与下载器（ST-Link）后编译下载；
4. 首次上电默认：灯关、17.5 V、冷色温，串口屏显示待机界面。

### 舞蹈机器人

Keil5 打开 `Keil5/LED.uvprojx`，选择 STM32F103 器件，编译下载；天问模块按 `tianwen.c` 的波特率与命令表配置。

### Web 界面

见 §7，无需构建工具，直接静态托管即可。

---

## 11. 版本演进

| 版本 | 主要内容 |
| --- | --- |
| `smart_bk1_20251108` | 最小系统：LED 电源串口控制、按键、红外遥控 |
| `smart_bk2_25251109` | 引入 BH1750 光照采集与天问语音模块 |
| `smart_bk3_20251111` | 增加 RTC 计时、MPU6050 坐姿检测、串口屏驱动 |
| `smart_bk3_20251113` | 迁移到 FreeRTOS，新增 PID 自动调光任务与三轴机械臂控制（最终版） |

---

## 12. 已知限制与后续计划

- 视觉识别（K210）仅有取流例程，未接入主控闭环；
- 研制报告中的无线通信、光电在位检测、桌面整理检测、机器人联动的完整逻辑尚未在固件中实现；
- 部分源文件为 GBK 编码（中文注释），在 UTF-8 环境下可能显示乱码，建议编辑器按 GBK 打开；
- 语音与舵机共用 PA2/PA3，复刻时需按实际硬件确认复用关系；
- 屏幕与 Web 端目前各自独立展示，尚未做统一数据网关。

---

## 13. 仓库裁剪说明

为满足「只上传源码」并控制仓库体积，以下内容未纳入版本库：

- `视频/`、`资料/`（演示视频与器件手册）；
- `文档/`（研制报告 docx，本地保留）；
- Keil 构建产物（`MDK-ARM/smart/`、`OBJ/`、`*.o/*.axf/*.map` 等）；
- ST 官方 `Drivers/`（HAL、CMSIS、DSP/NN 预编译库，可由 `smart.ioc` 重新生成）；
- 组态工程的图片/动画/字体输出目录（`PictureTemp/`、`output/`、`avi/`）；
- 语音合成 MP3 与 ASR 模型、压缩包（`.zip/.rar`）。

如需完整工程（含视频、资料、报告与构建产物），请参见项目本地归档。

---

## 14. 许可与合规

- **原创代码**：Copyright (c) 2026 Qinerh，保留所有权利，**仅供学习与个人研究**；未经许可不得商用、再分发或删除版权声明，详见 [LICENSE](LICENSE)。
- **第三方组件**：STM32 标准外设库/HAL（ST 许可）、FreeRTOS（MIT）、ARM CMSIS（Apache-2.0）、正点原子 SYSTEM 模板（原厂版权）、MaixPy 示例、Tailwind CSS（MIT）、Font Awesome Free（CC BY 4.0 / OFL / MIT）等，各自遵循原许可，详见 [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md)。
- **素材**：仓库不含第三方音乐、影视、游戏美术或角色语音；语音合成音频、ASR 模型与演示视频均未上传。
- **个人信息**：已清除工程文件中的 WiFi 凭据与调试器序列号，提交中不含手机号、住址等个人信息。
- **参考资料**：器件手册与研制报告未转载，避免版权文档二次分发。