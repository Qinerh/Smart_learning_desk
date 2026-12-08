# 第三方组件与许可声明（THIRD-PARTY NOTICES）

本仓库的**原创部分**（智能学习桌主控应用层、串口屏组态、Web 界面、机器人动作逻辑、文档）版权归项目作者所有。
以下第三方组件/资源随仓库分发或在其基础上修改，**各自适用其原始许可**，不因本仓库的整体声明而改变。

| 组件 | 位置 | 许可 / 说明 |
| --- | --- | --- |
| STM32F10x 标准外设库 V3.5 | `代码/舞蹈机器人/.../Keil5/STM32F10x_FWLib/` | © 2011 STMicroelectronics，MCD-ST Liberty SW License Agreement V2。允许在保留版权声明的前提下再分发；文件头版权与免责声明已原样保留。 |
| STM32F4 HAL / CMSIS | 未入库（由 `smart.ioc` 经 CubeMX 生成） | © STMicroelectronics，适用 ST 的 SLA0044 / MCD-ST Liberty 许可；重新生成时请保留原始声明。 |
| FreeRTOS Kernel V10.3.1 | `代码/F407本地主控代码/*/Middlewares/Third_Party/FreeRTOS/` | MIT License，© Amazon.com, Inc.；源文件头部 MIT 声明已保留。 |
| ARM CMSIS Core / CMSIS-RTOS2 | `.../FreeRTOS/Source/CMSIS_RTOS_V2/`、`代码/舞蹈机器人/.../CORE/` | Apache License 2.0，© Arm Limited。 |
| 正点原子（ALIENTEK）SYSTEM 模板 | `代码/舞蹈机器人/.../Keil5/SYSTEM/`（delay/sys）、`代码/F407本地主控代码/*/Software/*/myiic.*` | © 广州市星翼电子科技有限公司，文件头版权声明已保留；仅在原厂授权范围内使用，**不可按本仓库许可再次授权**。 |
| MaixPy“Hello World”摄像头例程 | `代码/K210/Camera.py` | 源自 Sipeed MaixPy 示例（01Studio 译注），遵循 MaixPy 上游开源许可（以 Sipeed/MaixPy 仓库为准）。 |
| 圣合泰串口屏组态工程 | `代码/串口屏/` | 由圣合泰（SHT）组态软件生成，`.cfprj/.tft` 为工程文件；软件本身不随仓库分发。 |
| 天问语音平台工程 | `代码/舞蹈机器人/.../天问语音源码/` | 天问 Blockly 工程文件（`.hd`）与命令词表，平台本身不随仓库分发；语音合成音频与 ASR 模型未上传。 |
| Tailwind CSS | `代码/界面/*.html`（CDN 引入） | MIT License，© Tailwind Labs。 |
| Font Awesome Free 4.7 | `代码/界面/*.html`（CDN 引入） | 图标 CC BY 4.0、字体 SIL OFL 1.1、代码 MIT；按 CC BY 4.0 要求保留署名。 |
| 界面图标（cficon） | `代码/串口屏/.../cficon/` | 来源与授权待确认；如来自第三方图标库，请补充署名或替换为自制图标。 |

## 合规说明

- 仓库**不包含**任何第三方音乐、影视、游戏美术或角色语音素材；`model/voice/`、`model/asr/` 与演示视频均未上传。
- 语音工程中的提示词沿用了角色化人设称呼（“派蒙”），仅为本地原型演示，不代表与任何作品/权利方存在关联；正式发布前建议改为中性助手名称。
- 器件手册、研制报告等参考资料未入库，避免转载版权文档。
- 如权利方认为某文件使用不当，请提交 Issue，我们会在核实后删除或替换。