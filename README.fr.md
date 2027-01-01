![AmbientLED](Header.svg)

[English](README.md) · [Español](README.es.md) · **Français** · [Deutsch](README.de.md) · [Italiano](README.it.md) · [Português](README.pt.md) · [Русский](README.ru.md) · [简体中文](README.zh-Hans.md)

# AmbientLED 0.8.4 · Kext 0.5.3 · ServicioRGB 0.8.4

Les mises à jour incluent ServicioRGB. Pour restaurer les couleurs avant la connexion, installez ServicioRGB 0.8.4 depuis GitHub avant de mettre à jour l’application.

Installez ServicioRGB séparément pour restaurer l’éclairage avant la connexion. Pour masquer le poisson, désactivez l’ouverture à la connexion et quittez avec ⌘Q.

[ServicioRGB-0.8.4.pkg](https://github.com/kaoskinkae/AmbientLED/releases/download/v0.8.4/ServicioRGB-0.8.4.pkg) · [Z390 UD · #9900FF · kaoskinkae + Google AI](Research/0.8.2/) · [EN / ES](https://github.com/kaoskinkae/AmbientLED/releases/tag/v0.8.4) · [ServicioRGB 0.8.3](Research/0.8.3/)

Choisissez un dossier pour config.json et retrouvez le dernier profil appliqué à l’ouverture d’AmbientLED. Le lancement à la connexion est facultatif. macOS peut demander une autorisation administrateur. Conservez le kext 0.5.3.

Détection des LED améliorée et affichage de la dernière commande. Les couleurs changent pour la session en cours. Le profil du BIOS reste intact. Pasivo sert au diagnostic. Ne chargez jamais les deux kexts ensemble.

[AmbientLED.kext 0.5.3 · GitHub Releases](https://github.com/kaoskinkae/AmbientLED/releases/tag/v0.8.4)

[Estudio técnico · ES](Research/0.5.3/AmbientLED-0.5.3-Estudio.md) · [PDF · ES](Research/0.5.3/AmbientLED-0.5.3-Estudio.pdf)

> **[AmbientLED.kext 0.5.1](https://github.com/kaoskinkae/AmbientLED/releases/tag/kext-0.5.1) · Gigabyte Z390 UD · macOS Tahoe**
>
> Le Mac a démarré avec le kext expérimental. IORegistry affichait le nom de LPCB à `Internal@0,31,0`. Le pont était absent des Informations système → PCI.
>
> `8086:A305` · `AmbientLEDProtocol = 2` · `RGBWritable = Yes` · [SHA-256](Testing/0.5.1/SHA256SUMS)

Pilotez un ruban RGB 12 V branché sur LED_C depuis macOS Tahoe. Choisissez une couleur fixe ou rétablissez le cycle multicolore de la carte.

## Téléchargements

[![Application](https://img.shields.io/badge/Application-0.8.4-006a75?style=for-the-badge)](https://github.com/kaoskinkae/AmbientLED/releases/download/v0.8.4/AmbientLED-0.8.4-App.zip) [![Pilote](https://img.shields.io/badge/Pilote-0.5.3-006a75?style=for-the-badge)](https://github.com/kaoskinkae/AmbientLED/releases/download/v0.8.4/AmbientLED-0.5.3-Kext.zip) [![Sources](https://img.shields.io/badge/Sources-ZIP-006a75?style=for-the-badge)](https://github.com/kaoskinkae/AmbientLED/releases/download/v0.8.4/Source.zip)

[SHA-256](https://github.com/kaoskinkae/AmbientLED/releases/download/v0.8.4/SHA256SUMS) · [InsanelyMac](https://www.insanelymac.com/forum/topic/363601-ambientled-for-macos-tahoe-%E2%80%93-rgb-control-on-the-gigabyte-z390-ud-it8688e/)

## Installation

> Version expérimentale testée sur une Gigabyte Z390 UD Intel avec IT8688E. L’accès au firmware peut bloquer le démarrage. Gardez une EFI fonctionnelle sur un autre disque.

1. Copiez le kext dans EFI/OC/Kexts sur une clé USB de test et activez-le dans Kernel → Add.
2. Le kext 0.5.3 ne nécessite aucun argument de démarrage AmbientLED.
3. Démarrez sur la clé USB. Le globe permet de choisir la langue. Autorisation par session (15 min d’inactivité). Sparkle met à jour uniquement l’application.

```sh
ioreg -r -c Z390AmbientLED -l
```

`ProbeState = IDs` · `RGBWritable = Yes` · `AmbientLEDProtocol = 2`

[VirtualSMC](https://github.com/acidanthera/VirtualSMC) · [it87](https://github.com/frankcrawford/it87/blob/master/it87.c)
