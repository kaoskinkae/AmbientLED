![AmbientLED](Header.svg)

**English** · [Español](README.es.md) · [Français](README.fr.md) · [Deutsch](README.de.md) · [Italiano](README.it.md) · [Português](README.pt.md) · [Русский](README.ru.md) · [简体中文](README.zh-Hans.md)

# AmbientLED 0.7.1

The Liquid Glass header now shows “RGB lighting” in the selected language. Only the app needs updating.

Use the white fish in the menu bar for quick controls, optional sounds and hardware details. The app checks protocol compatibility. You can keep kext 0.5.1. Experimental 0.5.2 skips redundant writes and adds partial SMCSuperIO safeguards. Boot and RGB tests on hardware are pending. Test on a separate USB EFI. Pasivo is for diagnostics only. Never load both drivers.

[0.7.1 · GitHub Releases](https://github.com/kaoskinkae/AmbientLED/releases/tag/v0.7.1)

> **[AmbientLED.kext 0.5.1](https://github.com/kaoskinkae/AmbientLED/releases/tag/kext-0.5.1) · Gigabyte Z390 UD · macOS Tahoe**
>
> The test machine booted with the experimental kext. IORegistry showed the LPCB label at `Internal@0,31,0`. System Information → PCI omitted the bridge.
>
> `8086:A305` · `AmbientLEDProtocol = 2` · `RGBWritable = Yes` · [SHA-256](Testing/0.5.1/SHA256SUMS)

Control a 12 V RGB strip connected to LED_C directly from macOS Tahoe. Select a fixed colour or restore the hardware colour cycle.

## Downloads

[![App](https://img.shields.io/badge/App-0.7.1-006a75?style=for-the-badge)](https://github.com/kaoskinkae/AmbientLED/releases/download/v0.7.1/AmbientLED-0.7.1-App.zip) [![Driver](https://img.shields.io/badge/Driver-0.5.2-006a75?style=for-the-badge)](https://github.com/kaoskinkae/AmbientLED/releases/download/v0.7.1/AmbientLED-0.5.2-Kext.zip) [![Source](https://img.shields.io/badge/Source-ZIP-006a75?style=for-the-badge)](https://github.com/kaoskinkae/AmbientLED/releases/download/v0.7.1/Source.zip)

[SHA-256](https://github.com/kaoskinkae/AmbientLED/releases/download/v0.7.1/SHA256SUMS) · [InsanelyMac](https://www.insanelymac.com/forum/topic/363601-ambientled-for-macos-tahoe-%E2%80%93-rgb-control-on-the-gigabyte-z390-ud-it8688e/)

## Installation

> Experimental. Tested on one Intel Gigabyte Z390 UD with IT8688E. Firmware access can cause boot failures. Keep a working EFI on another drive.

1. Copy the kext into EFI/OC/Kexts on a test USB and enable it under Kernel → Add.
2. No AmbientLED boot argument is required with kext 0.5.2.
3. Boot from USB. Select a language with the globe. Authorise once per session (15 minutes idle). Sparkle updates the app only.

```sh
ioreg -r -c Z390AmbientLED -l
```

`ProbeState = IDs` · `RGBWritable = Yes` · `AmbientLEDProtocol = 2`

[VirtualSMC](https://github.com/acidanthera/VirtualSMC) · [it87](https://github.com/frankcrawford/it87/blob/master/it87.c)
