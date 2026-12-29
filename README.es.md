![AmbientLED](Header.svg)

[English](README.md) · **Español** · [Français](README.fr.md) · [Deutsch](README.de.md) · [Italiano](README.it.md) · [Português](README.pt.md) · [Русский](README.ru.md) · [简体中文](README.zh-Hans.md)

# AmbientLED 0.7.1

La cabecera Liquid Glass muestra «Iluminación RGB» en el idioma seleccionado. Solo necesitas actualizar la app.

El pez blanco de la barra de menús ofrece control rápido, sonidos opcionales e información del hardware. La app comprueba el protocolo y admite el kext 0.5.1. El 0.5.2 experimental evita escrituras redundantes y añade protección parcial frente a conflictos con SMCSuperIO. Falta probar arranque y RGB en hardware. Usa una EFI USB independiente. Pasivo solo sirve para diagnóstico. Nunca cargues ambos controladores.

[0.7.1 · GitHub Releases](https://github.com/kaoskinkae/AmbientLED/releases/tag/v0.7.1)

> **[AmbientLED.kext 0.5.1](https://github.com/kaoskinkae/AmbientLED/releases/tag/kext-0.5.1) · Gigabyte Z390 UD · macOS Tahoe**
>
> El equipo arrancó con el kext experimental. IORegistry mostró la etiqueta de LPCB en `Internal@0,31,0`. El puente quedó fuera de Información del Sistema → PCI.
>
> `8086:A305` · `AmbientLEDProtocol = 2` · `RGBWritable = Yes` · [SHA-256](Testing/0.5.1/SHA256SUMS)

Controla una tira RGB de 12 V conectada a LED_C desde macOS Tahoe. Elige un color fijo o recupera el ciclo multicolor de la placa.

## Descargas

[![Aplicación](https://img.shields.io/badge/Aplicaci%C3%B3n-0.7.1-006a75?style=for-the-badge)](https://github.com/kaoskinkae/AmbientLED/releases/download/v0.7.1/AmbientLED-0.7.1-App.zip) [![Controlador](https://img.shields.io/badge/Controlador-0.5.2-006a75?style=for-the-badge)](https://github.com/kaoskinkae/AmbientLED/releases/download/v0.7.1/AmbientLED-0.5.2-Kext.zip) [![Código](https://img.shields.io/badge/C%C3%B3digo-ZIP-006a75?style=for-the-badge)](https://github.com/kaoskinkae/AmbientLED/releases/download/v0.7.1/Source.zip)

[SHA-256](https://github.com/kaoskinkae/AmbientLED/releases/download/v0.7.1/SHA256SUMS) · [InsanelyMac](https://www.insanelymac.com/forum/topic/363601-ambientled-for-macos-tahoe-%E2%80%93-rgb-control-on-the-gigabyte-z390-ud-it8688e/)

## Instalación

> Experimental. Probado en una Gigabyte Z390 UD Intel con IT8688E. El acceso al firmware puede bloquear el arranque. Conserva una EFI funcional en otro disco.

1. Copia el kext en EFI/OC/Kexts de un USB de pruebas y actívalo en Kernel → Add.
2. El kext 0.5.2 no requiere argumentos de arranque de AmbientLED.
3. Arranca desde el USB. Elige idioma con el globo. Autoriza una vez por sesión (15 minutos de inactividad). Sparkle solo actualiza la aplicación.

```sh
ioreg -r -c Z390AmbientLED -l
```

`ProbeState = IDs` · `RGBWritable = Yes` · `AmbientLEDProtocol = 2`

[VirtualSMC](https://github.com/acidanthera/VirtualSMC) · [it87](https://github.com/frankcrawford/it87/blob/master/it87.c)
