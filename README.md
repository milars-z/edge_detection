# DeepDiff-Pi (C++ / Raspberry Pi 5)

## 📄备注
该项目还在整合中

## 🧠项目介绍

基于深度学习特征的背景减除与物体识别系统。专为 **Raspberry Pi 5** 优化，采用 **C++ & OpenCV DNN** 实现。

本项目不依赖 YOLO 等预训练的目标检测网络，而是通过提取 **MobileNetV2** 的浅层特征进行差分计算。这使得系统具备 **Zero-Shot（零样本）** 能力——无需训练即可检测任何与背景不同的异常物体，并支持特征保存与重识别（ReID）。

![C++](https://img.shields.io/badge/C++-17-blue.svg) ![OpenCV](https://img.shields.io/badge/OpenCV-4.x-green.svg) ![Platform](https://img.shields.io/badge/Platform-Raspberry%20Pi%205-red.svg)

## 📸 效果展示 (Demo)

| 单物体检测 (Detection) | 多物体识别 (Recognition) |
| :---: | :---: |
| <img src="pic/single_obj.png" width="400" /> | <img src="pic/multiobj_1.png" width="300" /> |
| *检测未知物体并标记位置* | *识别已注册的物体 ID (如 obj_1)* |

| 多角度检测 (Multi angle detection) |
| :---: |
| <img src="pic/single_obj_1.png" width="400" /> |
| <img src="pic/single_obj_2.png" width="400" /> |
| <img src="pic/single_obj_3.png" width="400" /> |
| *通过多次学习实现多角度高精度检测* |

| 多物体识别 (Recognition) |
| :---: |
| <img src="pic/multiobj_2.png" width="400" /> |
| <img src="pic/multiobj_3.png" width="400" /> |



## ✨ 核心功能 (Features)

1.  **深度特征背景减除**: 利用 CNN 特征图（Feature Map）计算欧氏距离，比传统像素级减除（如 GMM）更抗光照干扰。
2.  **零样本检测 (Zero-Shot)**: 不需要标注数据训练，只要有一张背景图，即可检测任何新增物体。
3.  **物体特征重识别 (ReID)**: 支持提取检测框内的特征向量，保存到本地 YAML 数据库，并进行身份匹配。支持多次特征学习增加精度
4.  **极致性能优化**:
    *   针对树莓派 5 单核优化，单核30FPS正常运行
    *   支持 `taskset` 绑核运行，不影响系统其他任务。

## 🛠️ 依赖环境 (Prerequisites)

*   **硬件**: Raspberry Pi 5 (推荐) 或其他 Linux 设备
*   **操作系统**: Raspberry Pi OS (Bookworm) / Ubuntu
*   **软件库**:
    *   OpenCV 4.x (需包含 DNN 模块)
    *   CMake 3.10+
    *   GCC/G++ 编译器
