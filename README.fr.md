![AmbientLED](Header.svg)

[English](README.md) · [Español](README.es.md) · **Français** · [Deutsch](README.de.md) · [Italiano](README.it.md) · [Português](README.pt.md) · [Русский](README.ru.md) · [简体中文](README.zh-Hans.md)

# AmbientLED 0.4.1

Pilotez un ruban RGB 12 V branché sur LED_C depuis macOS Tahoe. Choisissez une couleur fixe ou rétablissez le cycle multicolore de la carte.

## Téléchargements

[![Application](https://img.shields.io/badge/Application-0.4.1-006a75?style=for-the-badge)](https://github.com/kaoskinkae/AmbientLED/releases/download/v0.4.1/AmbientLED-0.4.1-App.zip) [![Pilote](https://img.shields.io/badge/Pilote-0.4.0-006a75?style=for-the-badge)](https://github.com/kaoskinkae/AmbientLED/releases/download/v0.4.1/AmbientLED-0.4.0-Kext.zip) [![Sources](https://img.shields.io/badge/Sources-ZIP-006a75?style=for-the-badge)](https://github.com/kaoskinkae/AmbientLED/releases/download/v0.4.1/Codigo.zip)

[SHA-256](https://github.com/kaoskinkae/AmbientLED/releases/download/v0.4.1/SHA256SUMS) · [InsanelyMac](https://www.insanelymac.com/forum/topic/363601-ambientled-for-macos-tahoe-%E2%80%93-rgb-control-on-the-gigabyte-z390-ud-it8688e/)

## Installation

> Version expérimentale testée sur une Gigabyte Z390 UD Intel avec IT8688E. L’accès au firmware peut bloquer le démarrage. Gardez une EFI fonctionnelle sur un autre disque.

1. Copiez le kext dans EFI/OC/Kexts sur une clé USB de test et activez-le dans Kernel → Add.
2. Ajoutez `z390ledprobe=1` aux boot-args existants pour le kext 0.4.0. Le mode verbeux est facultatif.
3. Démarrez sur la clé, ouvrez l’application et cliquez sur « Aplicar a la tira ». Chaque modification nécessite une autorisation administrateur.

Pour revenir en arrière, démarrez avec l’EFI d’origine. L’interface est en espagnol.

```sh
ioreg -r -c Z390AmbientLED -l
```

`ProbeState = IDs` · `RGBWritable = Yes` · `AmbientLEDProtocol = 2`

[VirtualSMC](https://github.com/acidanthera/VirtualSMC) · [it87](https://github.com/frankcrawford/it87/blob/master/it87.c)
