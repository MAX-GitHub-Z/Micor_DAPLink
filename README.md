 [中文](./Doc/zh/README_zh.md) | [English](./Doc/en/README_en.md)

<div align="center">

  <!-- 动态宽度分隔线 -->
  
  <img src="./../Micor_DAPLink_log2.png" width="100%">
  
   <!-- ![Micor_DAPLink_Log](./Doc/Micor_DAPLink_log.png)-->
  <!-- 主标题 -->
  <h1>
     <!-- <img src="assets/rocket.png" width="40"> -->
    <span style="color: #ff6b6b">Micor</span>
    <span style="color: #4ecdc4">DAPLink</span>
    <!-- <img src="assets/rocket.png" width="40"> -->
  </h1>
  
  <!-- 副标题 -->
  <h3>实现精简的DAPLink</h3>
  
  <!-- 徽章区 -->
  <p>
  
[![Latest Release](https://img.shields.io/github/v/release/MAX-GitHub-Z/Micor_DAPLink?include_prereleases&label=最新版本&logo=github&logoColor=white)](https://github.com/MAX-GitHub-Z/Micor_DAPLink/releases) 
[![Release Date](https://img.shields.io/github/release-date/MAX-GitHub-Z/Micor_DAPLink?include_prereleases&label=发布时间&logo=github&logoColor=white)](https://github.com/MAX-GitHub-Z/Micor_DAPLink/releases)
[![GitHub License](https://img.shields.io/github/license/MAX-GitHub-Z/Micor_DAPLink?color=blue&logo=github&logoColor=white)](LICENSE)
[![Downloads](https://img.shields.io/github/downloads/MAX-GitHub-Z/Micor_DAPLink/total?logo=github&logoColor=white)](https://github.com/MAX-GitHub-Z/Micor_DAPLink/releases)

  </p>
  
  <!-- 按钮区 -->
   <!-- 目前不需要 暂不添加
  <p>
    [![Open in GitHub](https://img.shields.io/badge/View-GitHub-black?logo=github&style=flat-square)](https://github.com/username/repo)
    [![Download ZIP](https://img.shields.io/badge/Download-ZIP-blue?style=flat-square)](https://github.com/username/repo/archive/refs/heads/main.zip)
  </p>
   -->
  <!-- 动态宽度分隔线 -->
<!--  <img src="https://user-images.githubusercontent.com/.../bottom-bar.svg" width="100%"> -->
</div>

# 项目简介

这是一个Micor DAPLink 项目 该项目在参考[DAPLINK](https://github.com/ARMmbed/DAPLink?tab=readme-ov-file)的源码基础上 基于[STM32F103C8T6_CMSIS-DAP_SW](https://github.com/RadioOperator/STM32F103C8T6_CMSIS-DAP_SWO)项目进行开发
该项目的目标是 去除DAPLink源码中多余的文件 来实现精简版的DAPLink固件

# 实现过程
在具体实现过程中 发现ST的USB库 很难使用 因此找了一个开源的USB库进行使用，经过评估之后，发现[TinyUSB](https://github.com/hathach/tinyusb)是一个很好的USB驱动开源库 因此使用该库实现相关功能.同时发现RAM有开源[CMSIS-DAP](https://github.com/ARM-software/CMSIS-DAP),可以基于这个实现DAP，比从[DAPLINK](https://github.com/ARMmbed/DAPLink?tab=readme-ov-file)提取方便多了。
注意：但是该Tinyusb不支持arm_cc编译，即keilV5即一下版本编译，需要将版本升级到V6 
1、具体使用两个CDC和一个HID，但是CDC部分 只做了回传 
2、在配置tinyusb时 打开debug打印 注意看有没有报错，防止PMA申请失败，导致DAP可以识别但是不能使用

# 移植
大部分使用 STM32CubeMX 实现相关驱动 需要使能 USB之后 生成相关代码，注意USB的时钟即可，然后实现相关gpio控制代码即可
