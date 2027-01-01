![AmbientLED](Header.svg)

[English](README.md) · **Español** · [Français](README.fr.md) · [Deutsch](README.de.md) · [Italiano](README.it.md) · [Português](README.pt.md) · [Русский](README.ru.md) · [简体中文](README.zh-Hans.md)

# AmbientLED 0.8.4 · Kext 0.5.3 · ServicioRGB 0.8.4

Actualizaciones incluye ServicioRGB. Para recuperar el color antes de iniciar sesión, instala primero ServicioRGB 0.8.4 desde GitHub y después actualiza la aplicación.

Instala ServicioRGB por separado para recuperar la iluminación antes de iniciar sesión. Para arrancar sin el pez, desactiva «Abrir al iniciar sesión» y sal con ⌘Q.

[ServicioRGB-0.8.4.pkg](https://github.com/kaoskinkae/AmbientLED/releases/download/v0.8.4/ServicioRGB-0.8.4.pkg) · [Z390 UD · #9900FF · kaoskinkae + Google AI](Research/0.8.2/) · [EN / ES](https://github.com/kaoskinkae/AmbientLED/releases/tag/v0.8.4) · [ServicioRGB 0.8.3](Research/0.8.3/)

Elige una carpeta para config.json y recupera el último perfil aplicado al abrir AmbientLED. Abrir la app al iniciar sesión es opcional. macOS puede pedir autorización de administrador. Conserva el kext 0.5.3.

Mejora la detección de los LED y muestra la última orden aceptada. Los cambios de color duran la sesión. El perfil de la BIOS permanece intacto. Pasivo solo sirve para diagnóstico. Nunca cargues los dos kexts juntos.

[AmbientLED.kext 0.5.3 · GitHub Releases](https://github.com/kaoskinkae/AmbientLED/releases/tag/v0.8.4)

[Estudio técnico · ES](Research/0.5.3/AmbientLED-0.5.3-Estudio.md) · [PDF · ES](Research/0.5.3/AmbientLED-0.5.3-Estudio.pdf)

> **[AmbientLED.kext 0.5.1](https://github.com/kaoskinkae/AmbientLED/releases/tag/kext-0.5.1) · Gigabyte Z390 UD · macOS Tahoe**
>
> El equipo arrancó con el kext experimental. IORegistry mostró la etiqueta de LPCB en `Internal@0,31,0`. El puente quedó fuera de Información del Sistema → PCI.
>
> `8086:A305` · `AmbientLEDProtocol = 2` · `RGBWritable = Yes` · [SHA-256](Testing/0.5.1/SHA256SUMS)

Controla una tira RGB de 12 V conectada a LED_C desde macOS Tahoe. Elige un color fijo o recupera el ciclo multicolor de la placa.

## Descargas

[![Aplicación](https://img.shields.io/badge/Aplicaci%C3%B3n-0.8.4-006a75?style=for-the-badge)](https://github.com/kaoskinkae/AmbientLED/releases/download/v0.8.4/AmbientLED-0.8.4-App.zip) [![Controlador](https://img.shields.io/badge/Controlador-0.5.3-006a75?style=for-the-badge)](https://github.com/kaoskinkae/AmbientLED/releases/download/v0.8.4/AmbientLED-0.5.3-Kext.zip) [![Código](https://img.shields.io/badge/C%C3%B3digo-ZIP-006a75?style=for-the-badge)](https://github.com/kaoskinkae/AmbientLED/releases/download/v0.8.4/Source.zip)

[SHA-256](https://github.com/kaoskinkae/AmbientLED/releases/download/v0.8.4/SHA256SUMS) · [InsanelyMac](https://www.insanelymac.com/forum/topic/363601-ambientled-for-macos-tahoe-%E2%80%93-rgb-control-on-the-gigabyte-z390-ud-it8688e/)

## Instalación

> Experimental. Probado en una Gigabyte Z390 UD Intel con IT8688E. El acceso al firmware puede bloquear el arranque. Conserva una EFI funcional en otro disco.

1. Copia el kext en EFI/OC/Kexts de un USB de pruebas y actívalo en Kernel → Add.
2. El kext 0.5.3 no requiere argumentos de arranque de AmbientLED.
3. Arranca desde el USB. Elige idioma con el globo. Autoriza una vez por sesión (15 minutos de inactividad). Sparkle solo actualiza la aplicación.

```sh
ioreg -r -c Z390AmbientLED -l
```

`ProbeState = IDs` · `RGBWritable = Yes` · `AmbientLEDProtocol = 2`

[VirtualSMC](https://github.com/acidanthera/VirtualSMC) · [it87](https://github.com/frankcrawford/it87/blob/master/it87.c)
