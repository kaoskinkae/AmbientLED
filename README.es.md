![AmbientLED](Header.svg)

[English](README.md) · **Español** · [Français](README.fr.md) · [Deutsch](README.de.md) · [Italiano](README.it.md) · [Português](README.pt.md) · [Русский](README.ru.md) · [简体中文](README.zh-Hans.md)

# AmbientLED 0.4.1

Controla una tira RGB de 12 V conectada a LED_C desde macOS Tahoe. Elige un color fijo o recupera el ciclo multicolor de la placa.

## Descargas

[![Aplicación](https://img.shields.io/badge/Aplicaci%C3%B3n-0.4.1-006a75?style=for-the-badge)](https://github.com/kaoskinkae/AmbientLED/releases/download/v0.4.1/AmbientLED-0.4.1-App.zip) [![Controlador](https://img.shields.io/badge/Controlador-0.4.0-006a75?style=for-the-badge)](https://github.com/kaoskinkae/AmbientLED/releases/download/v0.4.1/AmbientLED-0.4.0-Kext.zip) [![Código](https://img.shields.io/badge/C%C3%B3digo-ZIP-006a75?style=for-the-badge)](https://github.com/kaoskinkae/AmbientLED/releases/download/v0.4.1/Codigo.zip)

[SHA-256](https://github.com/kaoskinkae/AmbientLED/releases/download/v0.4.1/SHA256SUMS) · [InsanelyMac](https://www.insanelymac.com/forum/topic/363601-ambientled-for-macos-tahoe-%E2%80%93-rgb-control-on-the-gigabyte-z390-ud-it8688e/)

## Instalación

> Experimental. Probado en una Gigabyte Z390 UD Intel con IT8688E. El acceso al firmware puede bloquear el arranque. Conserva una EFI funcional en otro disco.

1. Copia el kext en EFI/OC/Kexts de un USB de pruebas y actívalo en Kernel → Add.
2. Añade `z390ledprobe=1` a los boot-args existentes para el kext 0.4.0. El modo detallado es opcional.
3. Arranca desde el USB, abre la aplicación y pulsa «Aplicar a la tira». Cada cambio requiere autorización de administrador.

Para volver atrás, arranca con la EFI original. La interfaz está en español.

```sh
ioreg -r -c Z390AmbientLED -l
```

`ProbeState = IDs` · `RGBWritable = Yes` · `AmbientLEDProtocol = 2`

[VirtualSMC](https://github.com/acidanthera/VirtualSMC) · [it87](https://github.com/frankcrawford/it87/blob/master/it87.c)
