![AmbientLED](Header.svg)

[English](README.md) · [Español](README.es.md) · [Français](README.fr.md) · [Deutsch](README.de.md) · [Italiano](README.it.md) · **Português** · [Русский](README.ru.md) · [简体中文](README.zh-Hans.md)

# AmbientLED 0.7.2

O cabeçalho Liquid Glass mostra «Iluminação RGB» no idioma escolhido. Atualize apenas a aplicação.

O peixe branco na barra de menus dá acesso aos controlos, sons opcionais e detalhes do hardware. A app verifica o protocolo e aceita o kext 0.5.1. A versão experimental 0.5.2 reduz escritas e alguns riscos de conflito com SMCSuperIO. Falta testar o arranque e RGB numa EFI USB separada. Pasivo serve apenas para diagnóstico. Nunca carregue os dois controladores.

[0.7.2 · GitHub Releases](https://github.com/kaoskinkae/AmbientLED/releases/tag/v0.7.2)

> **[AmbientLED.kext 0.5.1](https://github.com/kaoskinkae/AmbientLED/releases/tag/kext-0.5.1) · Gigabyte Z390 UD · macOS Tahoe**
>
> O computador arrancou com o kext experimental. O IORegistry mostrou o nome de LPCB em `Internal@0,31,0`. A ponte não apareceu em Informação do Sistema → PCI.
>
> `8086:A305` · `AmbientLEDProtocol = 2` · `RGBWritable = Yes` · [SHA-256](Testing/0.5.1/SHA256SUMS)

Controle uma fita RGB de 12 V ligada ao conector LED_C no macOS Tahoe. Escolha uma cor fixa ou restaure o ciclo multicolorido da placa.

## Downloads

[![Aplicativo](https://img.shields.io/badge/Aplicativo-0.7.2-006a75?style=for-the-badge)](https://github.com/kaoskinkae/AmbientLED/releases/download/v0.7.2/AmbientLED-0.7.2-App.zip) [![Driver](https://img.shields.io/badge/Driver-0.5.2-006a75?style=for-the-badge)](https://github.com/kaoskinkae/AmbientLED/releases/download/v0.7.2/AmbientLED-0.5.2-Kext.zip) [![Código](https://img.shields.io/badge/C%C3%B3digo-ZIP-006a75?style=for-the-badge)](https://github.com/kaoskinkae/AmbientLED/releases/download/v0.7.2/Source.zip)

[SHA-256](https://github.com/kaoskinkae/AmbientLED/releases/download/v0.7.2/SHA256SUMS) · [InsanelyMac](https://www.insanelymac.com/forum/topic/363601-ambientled-for-macos-tahoe-%E2%80%93-rgb-control-on-the-gigabyte-z390-ud-it8688e/)

## Instalação

> Versão experimental testada em uma Gigabyte Z390 UD Intel com IT8688E. O acesso ao firmware pode impedir a inicialização. Mantenha uma EFI funcional em outro disco.

1. Copie o kext para EFI/OC/Kexts em um pendrive de teste e ative-o em Kernel → Add.
2. O kext 0.5.2 dispensa argumentos de inicialização do AmbientLED.
3. Inicie pelo USB. Selecione o idioma no globo. Autorize por sessão (15 min de inatividade). O Sparkle atualiza apenas o aplicativo.

```sh
ioreg -r -c Z390AmbientLED -l
```

`ProbeState = IDs` · `RGBWritable = Yes` · `AmbientLEDProtocol = 2`

[VirtualSMC](https://github.com/acidanthera/VirtualSMC) · [it87](https://github.com/frankcrawford/it87/blob/master/it87.c)
