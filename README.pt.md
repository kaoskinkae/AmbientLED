![AmbientLED](Header.svg)

[English](README.md) · [Español](README.es.md) · [Français](README.fr.md) · [Deutsch](README.de.md) · [Italiano](README.it.md) · **Português** · [Русский](README.ru.md) · [简体中文](README.zh-Hans.md)

# AmbientLED 0.4.1

Controle uma fita RGB de 12 V ligada ao conector LED_C no macOS Tahoe. Escolha uma cor fixa ou restaure o ciclo multicolorido da placa.

## Downloads

[![Aplicativo](https://img.shields.io/badge/Aplicativo-0.4.1-006a75?style=for-the-badge)](https://github.com/kaoskinkae/AmbientLED/releases/download/v0.4.1/AmbientLED-0.4.1-App.zip) [![Driver](https://img.shields.io/badge/Driver-0.4.0-006a75?style=for-the-badge)](https://github.com/kaoskinkae/AmbientLED/releases/download/v0.4.1/AmbientLED-0.4.0-Kext.zip) [![Código](https://img.shields.io/badge/C%C3%B3digo-ZIP-006a75?style=for-the-badge)](https://github.com/kaoskinkae/AmbientLED/releases/download/v0.4.1/Codigo.zip)

[SHA-256](https://github.com/kaoskinkae/AmbientLED/releases/download/v0.4.1/SHA256SUMS) · [InsanelyMac](https://www.insanelymac.com/forum/topic/363601-ambientled-for-macos-tahoe-%E2%80%93-rgb-control-on-the-gigabyte-z390-ud-it8688e/)

## Instalação

> Versão experimental testada em uma Gigabyte Z390 UD Intel com IT8688E. O acesso ao firmware pode impedir a inicialização. Mantenha uma EFI funcional em outro disco.

1. Copie o kext para EFI/OC/Kexts em um pendrive de teste e ative-o em Kernel → Add.
2. Acrescente `z390ledprobe=1` aos boot-args existentes para o kext 0.4.0. O modo detalhado é opcional.
3. Inicialize pelo pendrive, abra o aplicativo e clique em “Aplicar a la tira”. Cada alteração exige autorização de administrador.

Para reverter, inicialize com a EFI original. A interface está em espanhol.

```sh
ioreg -r -c Z390AmbientLED -l
```

`ProbeState = IDs` · `RGBWritable = Yes` · `AmbientLEDProtocol = 2`

[VirtualSMC](https://github.com/acidanthera/VirtualSMC) · [it87](https://github.com/frankcrawford/it87/blob/master/it87.c)
