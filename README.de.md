![AmbientLED](Header.svg)

[English](README.md) · [Español](README.es.md) · [Français](README.fr.md) · **Deutsch** · [Italiano](README.it.md) · [Português](README.pt.md) · [Русский](README.ru.md) · [简体中文](README.zh-Hans.md)

# AmbientLED 0.8.4 · Kext 0.5.3 · ServicioRGB 0.8.4

Die Updateansicht zeigt jetzt ServicioRGB. Für Licht vor der Anmeldung zuerst ServicioRGB 0.8.4 von GitHub installieren, dann die App aktualisieren.

ServicioRGB separat installieren. Die Beleuchtung wird vor der Anmeldung wiederhergestellt. Für einen Start ohne Fisch „Bei Anmeldung öffnen“ deaktivieren und die App mit ⌘Q beenden.

[ServicioRGB-0.8.4.pkg](https://github.com/kaoskinkae/AmbientLED/releases/download/v0.8.4/ServicioRGB-0.8.4.pkg) · [Z390 UD · #9900FF · kaoskinkae + Google AI](Research/0.8.2/) · [EN / ES](https://github.com/kaoskinkae/AmbientLED/releases/tag/v0.8.4) · [ServicioRGB 0.8.3](Research/0.8.3/)

Wähle einen Ordner für config.json und stelle beim Öffnen von AmbientLED das zuletzt angewendete Profil wieder her. Der Start bei der Anmeldung ist optional. macOS kann Administratorrechte anfordern. Behalte Kext 0.5.3.

Verbesserte LED-Erkennung und Anzeige des letzten Befehls. Farbänderungen gelten für die Sitzung. Das BIOS-Profil bleibt unverändert. Pasivo dient nur zur Diagnose. Nie beide Kexts gleichzeitig laden.

[AmbientLED.kext 0.5.3 · GitHub Releases](https://github.com/kaoskinkae/AmbientLED/releases/tag/v0.8.4)

[Estudio técnico · ES](Research/0.5.3/AmbientLED-0.5.3-Estudio.md) · [PDF · ES](Research/0.5.3/AmbientLED-0.5.3-Estudio.pdf)

> **[AmbientLED.kext 0.5.1](https://github.com/kaoskinkae/AmbientLED/releases/tag/kext-0.5.1) · Gigabyte Z390 UD · macOS Tahoe**
>
> Der Testrechner startete mit der experimentellen Kext. IORegistry zeigte die LPCB-Bezeichnung unter `Internal@0,31,0`. Unter Systeminformationen → PCI fehlte die Brücke.
>
> `8086:A305` · `AmbientLEDProtocol = 2` · `RGBWritable = Yes` · [SHA-256](Testing/0.5.1/SHA256SUMS)

Steuere einen 12-V-RGB-Streifen am LED_C-Anschluss unter macOS Tahoe. Wähle eine feste Farbe oder den automatischen Farbwechsel des Mainboards.

## Downloads

[![App](https://img.shields.io/badge/App-0.8.4-006a75?style=for-the-badge)](https://github.com/kaoskinkae/AmbientLED/releases/download/v0.8.4/AmbientLED-0.8.4-App.zip) [![Treiber](https://img.shields.io/badge/Treiber-0.5.3-006a75?style=for-the-badge)](https://github.com/kaoskinkae/AmbientLED/releases/download/v0.8.4/AmbientLED-0.5.3-Kext.zip) [![Quellcode](https://img.shields.io/badge/Quellcode-ZIP-006a75?style=for-the-badge)](https://github.com/kaoskinkae/AmbientLED/releases/download/v0.8.4/Source.zip)

[SHA-256](https://github.com/kaoskinkae/AmbientLED/releases/download/v0.8.4/SHA256SUMS) · [InsanelyMac](https://www.insanelymac.com/forum/topic/363601-ambientled-for-macos-tahoe-%E2%80%93-rgb-control-on-the-gigabyte-z390-ud-it8688e/)

## Installation

> Experimentell. Auf einem Intel-System mit Gigabyte Z390 UD und IT8688E getestet. Der Firmwarezugriff kann den Start blockieren. Bewahre eine funktionierende EFI auf einem anderen Laufwerk auf.

1. Kopiere den Kext auf einem Test-USB-Stick nach EFI/OC/Kexts und aktiviere ihn unter Kernel → Add.
2. Kext 0.5.3 benötigt keine AmbientLED-Startargumente.
3. Vom USB-Stick starten. Sprache über den Globus wählen. Freigabe pro Sitzung (15 Min. Inaktivität). Sparkle aktualisiert nur die App.

```sh
ioreg -r -c Z390AmbientLED -l
```

`ProbeState = IDs` · `RGBWritable = Yes` · `AmbientLEDProtocol = 2`

[VirtualSMC](https://github.com/acidanthera/VirtualSMC) · [it87](https://github.com/frankcrawford/it87/blob/master/it87.c)
