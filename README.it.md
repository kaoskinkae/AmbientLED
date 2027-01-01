![AmbientLED](Header.svg)

[English](README.md) · [Español](README.es.md) · [Français](README.fr.md) · [Deutsch](README.de.md) · **Italiano** · [Português](README.pt.md) · [Русский](README.ru.md) · [简体中文](README.zh-Hans.md)

# AmbientLED 0.8.4 · Kext 0.5.3 · ServicioRGB 0.8.4

Aggiornamenti include ServicioRGB. Per ripristinare il colore prima del login, installa ServicioRGB 0.8.4 da GitHub prima di aggiornare l’app.

Installa ServicioRGB separatamente per ripristinare le luci prima del login. Per nascondere il pesce, disattiva l’apertura al login ed esci con ⌘Q.

[ServicioRGB-0.8.4.pkg](https://github.com/kaoskinkae/AmbientLED/releases/download/v0.8.4/ServicioRGB-0.8.4.pkg) · [Z390 UD · #9900FF · kaoskinkae + Google AI](Research/0.8.2/) · [EN / ES](https://github.com/kaoskinkae/AmbientLED/releases/tag/v0.8.4) · [ServicioRGB 0.8.3](Research/0.8.3/)

Scegli una cartella per config.json e ripristina l’ultimo profilo applicato all’apertura di AmbientLED. L’avvio al login è facoltativo. macOS può richiedere i permessi di amministratore. Mantieni il kext 0.5.3.

Rilevamento LED migliorato e ultima richiesta visibile. I colori cambiano per la sessione corrente. Il profilo BIOS resta invariato. Pasivo serve solo per la diagnosi. Non caricare entrambi i kext insieme.

[AmbientLED.kext 0.5.3 · GitHub Releases](https://github.com/kaoskinkae/AmbientLED/releases/tag/v0.8.4)

[Estudio técnico · ES](Research/0.5.3/AmbientLED-0.5.3-Estudio.md) · [PDF · ES](Research/0.5.3/AmbientLED-0.5.3-Estudio.pdf)

> **[AmbientLED.kext 0.5.1](https://github.com/kaoskinkae/AmbientLED/releases/tag/kext-0.5.1) · Gigabyte Z390 UD · macOS Tahoe**
>
> Il sistema si è avviato con il kext sperimentale. IORegistry mostrava il nome di LPCB in `Internal@0,31,0`. Il ponte era assente da Informazioni di Sistema → PCI.
>
> `8086:A305` · `AmbientLEDProtocol = 2` · `RGBWritable = Yes` · [SHA-256](Testing/0.5.1/SHA256SUMS)

Controlla una striscia RGB da 12 V collegata a LED_C da macOS Tahoe. Scegli un colore fisso o ripristina il ciclo multicolore della scheda.

## Download

[![App](https://img.shields.io/badge/App-0.8.4-006a75?style=for-the-badge)](https://github.com/kaoskinkae/AmbientLED/releases/download/v0.8.4/AmbientLED-0.8.4-App.zip) [![Driver](https://img.shields.io/badge/Driver-0.5.3-006a75?style=for-the-badge)](https://github.com/kaoskinkae/AmbientLED/releases/download/v0.8.4/AmbientLED-0.5.3-Kext.zip) [![Sorgenti](https://img.shields.io/badge/Sorgenti-ZIP-006a75?style=for-the-badge)](https://github.com/kaoskinkae/AmbientLED/releases/download/v0.8.4/Source.zip)

[SHA-256](https://github.com/kaoskinkae/AmbientLED/releases/download/v0.8.4/SHA256SUMS) · [InsanelyMac](https://www.insanelymac.com/forum/topic/363601-ambientled-for-macos-tahoe-%E2%80%93-rgb-control-on-the-gigabyte-z390-ud-it8688e/)

## Installazione

> Versione sperimentale provata su una Gigabyte Z390 UD Intel con IT8688E. L’accesso al firmware può bloccare l’avvio. Conserva una EFI funzionante su un altro disco.

1. Copia il kext in EFI/OC/Kexts su una chiavetta USB di prova e attivalo in Kernel → Add.
2. Il kext 0.5.3 non richiede argomenti di avvio AmbientLED.
3. Avvia da USB. Scegli la lingua con il globo. Autorizzazione per sessione (15 min di inattività). Sparkle aggiorna solo l’app.

```sh
ioreg -r -c Z390AmbientLED -l
```

`ProbeState = IDs` · `RGBWritable = Yes` · `AmbientLEDProtocol = 2`

[VirtualSMC](https://github.com/acidanthera/VirtualSMC) · [it87](https://github.com/frankcrawford/it87/blob/master/it87.c)
