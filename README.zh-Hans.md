![AmbientLED](Header.svg)

[English](README.md) · [Español](README.es.md) · [Français](README.fr.md) · [Deutsch](README.de.md) · [Italiano](README.it.md) · [Português](README.pt.md) · [Русский](README.ru.md) · **简体中文**

# AmbientLED 0.4.1

在 macOS Tahoe 中控制连接至 LED_C 的 12 V RGB 灯带。可以选择固定颜色，也可以恢复主板的自动变色模式。

## 下载

[![应用](https://img.shields.io/badge/%E5%BA%94%E7%94%A8-0.4.1-006a75?style=for-the-badge)](https://github.com/kaoskinkae/AmbientLED/releases/download/v0.4.1/AmbientLED-0.4.1-App.zip) [![驱动](https://img.shields.io/badge/%E9%A9%B1%E5%8A%A8-0.4.0-006a75?style=for-the-badge)](https://github.com/kaoskinkae/AmbientLED/releases/download/v0.4.1/AmbientLED-0.4.0-Kext.zip) [![源码](https://img.shields.io/badge/%E6%BA%90%E7%A0%81-ZIP-006a75?style=for-the-badge)](https://github.com/kaoskinkae/AmbientLED/releases/download/v0.4.1/Codigo.zip)

[SHA-256](https://github.com/kaoskinkae/AmbientLED/releases/download/v0.4.1/SHA256SUMS) · [InsanelyMac](https://www.insanelymac.com/forum/topic/363601-ambientled-for-macos-tahoe-%E2%80%93-rgb-control-on-the-gigabyte-z390-ud-it8688e/)

## 安装

> 实验版本，仅在一台配备 IT8688E 的技嘉 Z390 UD 英特尔平台上测试过。访问固件可能导致无法启动。请在另一块磁盘上保留可用的 EFI。

1. 将 kext 复制到测试 U 盘的 EFI/OC/Kexts 目录，并在 Kernel → Add 中启用。
2. 使用 0.4.0 版 kext 时，请在现有 boot-args 后添加 `z390ledprobe=1`。详细启动模式可选。
3. 从 U 盘启动，打开应用并点击“Aplicar a la tira”。每次更改都需要管理员授权。

如需回退，请使用原来的 EFI 启动。应用界面为西班牙语。

```sh
ioreg -r -c Z390AmbientLED -l
```

`ProbeState = IDs` · `RGBWritable = Yes` · `AmbientLEDProtocol = 2`

[VirtualSMC](https://github.com/acidanthera/VirtualSMC) · [it87](https://github.com/frankcrawford/it87/blob/master/it87.c)
