![AmbientLED](Header.svg)

[English](README.md) · [Español](README.es.md) · [Français](README.fr.md) · **Deutsch** · [Italiano](README.it.md) · [Português](README.pt.md) · [Русский](README.ru.md) · [简体中文](README.zh-Hans.md)

# AmbientLED 0.4.1

Steuere einen 12-V-RGB-Streifen am LED_C-Anschluss unter macOS Tahoe. Wähle eine feste Farbe oder den automatischen Farbwechsel des Mainboards.

## Downloads

[![App](https://img.shields.io/badge/App-0.4.1-006a75?style=for-the-badge)](https://github.com/kaoskinkae/AmbientLED/releases/download/v0.4.1/AmbientLED-0.4.1-App.zip) [![Treiber](https://img.shields.io/badge/Treiber-0.4.0-006a75?style=for-the-badge)](https://github.com/kaoskinkae/AmbientLED/releases/download/v0.4.1/AmbientLED-0.4.0-Kext.zip) [![Quellcode](https://img.shields.io/badge/Quellcode-ZIP-006a75?style=for-the-badge)](https://github.com/kaoskinkae/AmbientLED/releases/download/v0.4.1/Codigo.zip)

[SHA-256](https://github.com/kaoskinkae/AmbientLED/releases/download/v0.4.1/SHA256SUMS) · [InsanelyMac](https://www.insanelymac.com/forum/topic/363601-ambientled-for-macos-tahoe-%E2%80%93-rgb-control-on-the-gigabyte-z390-ud-it8688e/)

## Installation

> Experimentell. Auf einem Intel-System mit Gigabyte Z390 UD und IT8688E getestet. Der Firmwarezugriff kann den Start blockieren. Bewahre eine funktionierende EFI auf einem anderen Laufwerk auf.

1. Kopiere den Kext auf einem Test-USB-Stick nach EFI/OC/Kexts und aktiviere ihn unter Kernel → Add.
2. Ergänze die vorhandenen boot-args für Kext 0.4.0 um `z390ledprobe=1`. Der ausführliche Startmodus ist optional.
3. Starte vom USB-Stick, öffne die App und klicke auf „Aplicar a la tira“. Jede Änderung erfordert eine Administratorfreigabe.

Zur Rückkehr starte mit der ursprünglichen EFI. Die Oberfläche ist auf Spanisch.

```sh
ioreg -r -c Z390AmbientLED -l
```

`ProbeState = IDs` · `RGBWritable = Yes` · `AmbientLEDProtocol = 2`

[VirtualSMC](https://github.com/acidanthera/VirtualSMC) · [it87](https://github.com/frankcrawford/it87/blob/master/it87.c)
