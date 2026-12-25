![AmbientLED](Header.svg)

**English** · [Español](README.es.md) · [Français](README.fr.md) · [Deutsch](README.de.md) · [Italiano](README.it.md) · [Português](README.pt.md) · [Русский](README.ru.md) · [简体中文](README.zh-Hans.md)

# AmbientLED 0.4.1

Control a 12 V RGB strip connected to LED_C directly from macOS Tahoe. Select a fixed colour or restore the hardware colour cycle.

## Downloads

[![App](https://img.shields.io/badge/App-0.4.1-006a75?style=for-the-badge)](https://github.com/kaoskinkae/AmbientLED/releases/download/v0.4.1/AmbientLED-0.4.1-App.zip) [![Driver](https://img.shields.io/badge/Driver-0.4.0-006a75?style=for-the-badge)](https://github.com/kaoskinkae/AmbientLED/releases/download/v0.4.1/AmbientLED-0.4.0-Kext.zip) [![Source](https://img.shields.io/badge/Source-ZIP-006a75?style=for-the-badge)](https://github.com/kaoskinkae/AmbientLED/releases/download/v0.4.1/Codigo.zip)

[SHA-256](https://github.com/kaoskinkae/AmbientLED/releases/download/v0.4.1/SHA256SUMS) · [InsanelyMac](https://www.insanelymac.com/forum/topic/363601-ambientled-for-macos-tahoe-%E2%80%93-rgb-control-on-the-gigabyte-z390-ud-it8688e/)

## Installation

> Experimental. Tested on one Intel Gigabyte Z390 UD with IT8688E. Firmware access can cause boot failures. Keep a working EFI on another drive.

1. Copy the kext into EFI/OC/Kexts on a test USB and enable it under Kernel → Add.
2. Append `z390ledprobe=1` to the existing boot-args for kext 0.4.0. Verbose mode is optional.
3. Boot from USB, open the app and click “Aplicar a la tira”. Each change requires administrator approval.

To roll back, boot the original EFI. The interface is in Spanish.

```sh
ioreg -r -c Z390AmbientLED -l
```

`ProbeState = IDs` · `RGBWritable = Yes` · `AmbientLEDProtocol = 2`

[VirtualSMC](https://github.com/acidanthera/VirtualSMC) · [it87](https://github.com/frankcrawford/it87/blob/master/it87.c)
