![AmbientLED](Header.svg)

[English](README.md) · [Español](README.es.md) · [Français](README.fr.md) · [Deutsch](README.de.md) · [Italiano](README.it.md) · [Português](README.pt.md) · [Русский](README.ru.md) · **简体中文**

# AmbientLED 0.8.4 · Kext 0.5.3 · ServicioRGB 0.8.4

更新窗口现已显示 ServicioRGB。如需在登录前恢复灯光，请先从 GitHub 安装 ServicioRGB 0.8.4，再更新应用。

单独安装 ServicioRGB 即可在登录前恢复灯光。如需隐藏菜单栏中的鱼，请关闭“登录时打开”并按 ⌘Q 退出。

[ServicioRGB-0.8.4.pkg](https://github.com/kaoskinkae/AmbientLED/releases/download/v0.8.4/ServicioRGB-0.8.4.pkg) · [Z390 UD · #9900FF · kaoskinkae + Google AI](Research/0.8.2/) · [EN / ES](https://github.com/kaoskinkae/AmbientLED/releases/tag/v0.8.4) · [ServicioRGB 0.8.3](Research/0.8.3/)

选择 config.json 的保存文件夹，打开 AmbientLED 时恢复上次应用的灯光配置。 可选择登录时打开。macOS 可能会请求管理员授权。请保留 kext 0.5.3。

改进了 LED 检测，可查看最近一次成功的指令。颜色更改仅对当前会话生效，BIOS 配置保持不变。Pasivo 仅用于诊断。请勿同时加载两个 kext。

[AmbientLED.kext 0.5.3 · GitHub Releases](https://github.com/kaoskinkae/AmbientLED/releases/tag/v0.8.4)

[Estudio técnico · ES](Research/0.5.3/AmbientLED-0.5.3-Estudio.md) · [PDF · ES](Research/0.5.3/AmbientLED-0.5.3-Estudio.pdf)

> **[AmbientLED.kext 0.5.1](https://github.com/kaoskinkae/AmbientLED/releases/tag/kext-0.5.1) · Gigabyte Z390 UD · macOS Tahoe**
>
> 测试机使用实验版 kext 成功启动。IORegistry 在 `Internal@0,31,0` 显示了 LPCB 标签。“系统信息”→ PCI 中未列出该桥。
>
> `8086:A305` · `AmbientLEDProtocol = 2` · `RGBWritable = Yes` · [SHA-256](Testing/0.5.1/SHA256SUMS)

在 macOS Tahoe 中控制连接至 LED_C 的 12 V RGB 灯带。可以选择固定颜色，也可以恢复主板的自动变色模式。

## 下载

[![应用](https://img.shields.io/badge/%E5%BA%94%E7%94%A8-0.8.4-006a75?style=for-the-badge)](https://github.com/kaoskinkae/AmbientLED/releases/download/v0.8.4/AmbientLED-0.8.4-App.zip) [![驱动](https://img.shields.io/badge/%E9%A9%B1%E5%8A%A8-0.5.3-006a75?style=for-the-badge)](https://github.com/kaoskinkae/AmbientLED/releases/download/v0.8.4/AmbientLED-0.5.3-Kext.zip) [![源码](https://img.shields.io/badge/%E6%BA%90%E7%A0%81-ZIP-006a75?style=for-the-badge)](https://github.com/kaoskinkae/AmbientLED/releases/download/v0.8.4/Source.zip)

[SHA-256](https://github.com/kaoskinkae/AmbientLED/releases/download/v0.8.4/SHA256SUMS) · [InsanelyMac](https://www.insanelymac.com/forum/topic/363601-ambientled-for-macos-tahoe-%E2%80%93-rgb-control-on-the-gigabyte-z390-ud-it8688e/)

## 安装

> 实验版本，仅在一台配备 IT8688E 的技嘉 Z390 UD 英特尔平台上测试过。访问固件可能导致无法启动。请在另一块磁盘上保留可用的 EFI。

1. 将 kext 复制到测试 U 盘的 EFI/OC/Kexts 目录，并在 Kernel → Add 中启用。
2. 0.5.3 版 kext 无需 AmbientLED 启动参数。
3. 从 USB 启动，点击地球图标选择语言。每个会话授权一次，闲置 15 分钟后失效。Sparkle 仅更新应用。

```sh
ioreg -r -c Z390AmbientLED -l
```

`ProbeState = IDs` · `RGBWritable = Yes` · `AmbientLEDProtocol = 2`

[VirtualSMC](https://github.com/acidanthera/VirtualSMC) · [it87](https://github.com/frankcrawford/it87/blob/master/it87.c)
