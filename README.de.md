![AmbientLED](Header.svg)

[English](README.md) · [Español](README.es.md) · [Français](README.fr.md) · **Deutsch** · [Italiano](README.it.md) · [Português](README.pt.md) · [Русский](README.ru.md) · [简体中文](README.zh-Hans.md)

# AmbientLED 0.7.1

Die Liquid-Glass-Kopfzeile zeigt „RGB-Beleuchtung“ in der gewählten Sprache. Nur die App muss aktualisiert werden.

Der weiße Fisch in der Menüleiste bietet Steuerung, optionale Töne und Hardwaredetails. Die App prüft das Protokoll und unterstützt Kext 0.5.1. Die experimentelle Version 0.5.2 vermeidet unnötige Schreibzugriffe und reduziert mögliche Konflikte mit SMCSuperIO. Start und RGB sind noch am Gerät zu testen. Eine separate USB-EFI verwenden. Pasivo dient nur zur Diagnose. Nie beide Treiber laden.

[0.7.1 · GitHub Releases](https://github.com/kaoskinkae/AmbientLED/releases/tag/v0.7.1)

> **[AmbientLED.kext 0.5.1](https://github.com/kaoskinkae/AmbientLED/releases/tag/kext-0.5.1) · Gigabyte Z390 UD · macOS Tahoe**
>
> Der Testrechner startete mit der experimentellen Kext. IORegistry zeigte die LPCB-Bezeichnung unter `Internal@0,31,0`. Unter Systeminformationen → PCI fehlte die Brücke.
>
> `8086:A305` · `AmbientLEDProtocol = 2` · `RGBWritable = Yes` · [SHA-256](Testing/0.5.1/SHA256SUMS)

Steuere einen 12-V-RGB-Streifen am LED_C-Anschluss unter macOS Tahoe. Wähle eine feste Farbe oder den automatischen Farbwechsel des Mainboards.

## Downloads

[![App](https://img.shields.io/badge/App-0.7.1-006a75?style=for-the-badge)](https://github.com/kaoskinkae/AmbientLED/releases/download/v0.7.1/AmbientLED-0.7.1-App.zip) [![Treiber](https://img.shields.io/badge/Treiber-0.5.2-006a75?style=for-the-badge)](https://github.com/kaoskinkae/AmbientLED/releases/download/v0.7.1/AmbientLED-0.5.2-Kext.zip) [![Quellcode](https://img.shields.io/badge/Quellcode-ZIP-006a75?style=for-the-badge)](https://github.com/kaoskinkae/AmbientLED/releases/download/v0.7.1/Source.zip)

[SHA-256](https://github.com/kaoskinkae/AmbientLED/releases/download/v0.7.1/SHA256SUMS) · [InsanelyMac](https://www.insanelymac.com/forum/topic/363601-ambientled-for-macos-tahoe-%E2%80%93-rgb-control-on-the-gigabyte-z390-ud-it8688e/)

## Installation

> Experimentell. Auf einem Intel-System mit Gigabyte Z390 UD und IT8688E getestet. Der Firmwarezugriff kann den Start blockieren. Bewahre eine funktionierende EFI auf einem anderen Laufwerk auf.

1. Kopiere den Kext auf einem Test-USB-Stick nach EFI/OC/Kexts und aktiviere ihn unter Kernel → Add.
2. Kext 0.5.2 benötigt keine AmbientLED-Startargumente.
3. Vom USB-Stick starten. Sprache über den Globus wählen. Freigabe pro Sitzung (15 Min. Inaktivität). Sparkle aktualisiert nur die App.

```sh
ioreg -r -c Z390AmbientLED -l
```

`ProbeState = IDs` · `RGBWritable = Yes` · `AmbientLEDProtocol = 2`

[VirtualSMC](https://github.com/acidanthera/VirtualSMC) · [it87](https://github.com/frankcrawford/it87/blob/master/it87.c)
