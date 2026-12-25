![AmbientLED](Header.svg)

[English](README.md) · [Español](README.es.md) · [Français](README.fr.md) · [Deutsch](README.de.md) · **Italiano** · [Português](README.pt.md) · [Русский](README.ru.md) · [简体中文](README.zh-Hans.md)

# AmbientLED 0.4.1

Controlla una striscia RGB da 12 V collegata a LED_C da macOS Tahoe. Scegli un colore fisso o ripristina il ciclo multicolore della scheda.

## Download

[![App](https://img.shields.io/badge/App-0.4.1-006a75?style=for-the-badge)](https://github.com/kaoskinkae/AmbientLED/releases/download/v0.4.1/AmbientLED-0.4.1-App.zip) [![Driver](https://img.shields.io/badge/Driver-0.4.0-006a75?style=for-the-badge)](https://github.com/kaoskinkae/AmbientLED/releases/download/v0.4.1/AmbientLED-0.4.0-Kext.zip) [![Sorgenti](https://img.shields.io/badge/Sorgenti-ZIP-006a75?style=for-the-badge)](https://github.com/kaoskinkae/AmbientLED/releases/download/v0.4.1/Codigo.zip)

[SHA-256](https://github.com/kaoskinkae/AmbientLED/releases/download/v0.4.1/SHA256SUMS) · [InsanelyMac](https://www.insanelymac.com/forum/topic/363601-ambientled-for-macos-tahoe-%E2%80%93-rgb-control-on-the-gigabyte-z390-ud-it8688e/)

## Installazione

> Versione sperimentale provata su una Gigabyte Z390 UD Intel con IT8688E. L’accesso al firmware può bloccare l’avvio. Conserva una EFI funzionante su un altro disco.

1. Copia il kext in EFI/OC/Kexts su una chiavetta USB di prova e attivalo in Kernel → Add.
2. Aggiungi `z390ledprobe=1` ai boot-args esistenti per il kext 0.4.0. La modalità dettagliata è facoltativa.
3. Avvia dalla chiavetta, apri l’app e premi «Aplicar a la tira». Ogni modifica richiede l’autorizzazione di un amministratore.

Per tornare indietro avvia con la EFI originale. L’interfaccia è in spagnolo.

```sh
ioreg -r -c Z390AmbientLED -l
```

`ProbeState = IDs` · `RGBWritable = Yes` · `AmbientLEDProtocol = 2`

[VirtualSMC](https://github.com/acidanthera/VirtualSMC) · [it87](https://github.com/frankcrawford/it87/blob/master/it87.c)
