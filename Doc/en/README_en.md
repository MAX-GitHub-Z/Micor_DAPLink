 [English](./README_en.md) | [中文](./../zh/README_zh.md) 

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
  <h3>Implement streamlined DAPLink</h3>
  
  <!-- 徽章区 -->
  <p>
  
[![Latest Release](https://img.shields.io/github/v/release/MAX-GitHub-Z/Micor_DAPLink?include_prereleases&label=latest-version&logo=github&logoColor=white)](https://github.com/MAX-GitHub-Z/Micor_DAPLink/releases) 
[![Release Date](https://img.shields.io/github/release-date/MAX-GitHub-Z/Micor_DAPLink?include_prereleases&label=latest-version&logo=github&logoColor=white)](https://github.com/MAX-GitHub-Z/Micor_DAPLink/releases)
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

# Project Brief

This is a Micor DAPLink project. This project is developed based on the [STM32F103C8T6_CMSIS-DAP_SW](https://github.com/RadioOperator/STM32F103C8T6_CMSIS-DAP_SWO) project, referring to the source code of [DAPLINK](https://github.com/ARMmbed/DAPLink?tab=readme-ov-file).
The goal of this project is to remove the redundant files in the DAPLink source code in order to achieve a streamlined version of the DAPLink firmware.

# Realization Process
During the specific implementation process, it was found that the USB library of ST was difficult to use. Therefore, an open-source USB library was chosen for use. After evaluation, it was discovered that [TinyUSB](https://github.com/hathach/tinyusb) is a very good open-source USB driver library. Thus, this library was used to implement the related functions. At the same time, it was found that there is an open-source [CMSIS-DAP](https://github.com/ARM-software/CMSIS-DAP) for RAM, which can be used to implement DAP based on this. It is much more convenient than extracting from [DAPLINK](https://github.com/ARMmbed/DAPLink?tab=readme-ov-file).

Note: However, this Tinyusb does not support arm_cc compilation. That is, for versions below Keil V5, compilation is required to be upgraded to V6.
1. Specifically, it uses two CDCs and one HID. However, the CDC part only performs data transmission.
2. When configuring Tinyusb, enable debug printing. Pay attention to checking for any errors to prevent PMA application failure, which could cause DAP to be recognized but not usable.

# Transplant procedure
Most of the implementations using STM32CubeMX for related drivers require enabling the USB first, then generating the corresponding code. Just pay attention to the USB clock, and then you can implement the related GPIO control code.