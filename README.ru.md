![AmbientLED](Header.svg)

[English](README.md) · [Español](README.es.md) · [Français](README.fr.md) · [Deutsch](README.de.md) · [Italiano](README.it.md) · [Português](README.pt.md) · **Русский** · [简体中文](README.zh-Hans.md)

# AmbientLED 0.7.1

В заголовке Liquid Glass появилась надпись «Подсветка RGB» на выбранном языке. Обновите только приложение.

Белая рыбка в строке меню открывает управление, звуки подтверждения и сведения об оборудовании. Приложение проверяет протокол и поддерживает kext 0.5.1. Экспериментальная версия 0.5.2 сокращает число записей и снижает риск конфликтов с SMCSuperIO. Загрузку и RGB ещё предстоит проверить на отдельной USB EFI. Pasivo предназначен только для диагностики. Не загружайте оба драйвера вместе.

[0.7.1 · GitHub Releases](https://github.com/kaoskinkae/AmbientLED/releases/tag/v0.7.1)

> **[AmbientLED.kext 0.5.1](https://github.com/kaoskinkae/AmbientLED/releases/tag/kext-0.5.1) · Gigabyte Z390 UD · macOS Tahoe**
>
> Система загрузилась с экспериментальным kext. В IORegistry появилась метка LPCB в `Internal@0,31,0`. В разделе «Информация о системе» → PCI мост не отображался.
>
> `8086:A305` · `AmbientLEDProtocol = 2` · `RGBWritable = Yes` · [SHA-256](Testing/0.5.1/SHA256SUMS)

Управляйте лентой RGB 12 В на разъёме LED_C из macOS Tahoe. Выберите постоянный цвет или включите аппаратную смену цветов.

## Загрузки

[![Приложение](https://img.shields.io/badge/%D0%9F%D1%80%D0%B8%D0%BB%D0%BE%D0%B6%D0%B5%D0%BD%D0%B8%D0%B5-0.7.1-006a75?style=for-the-badge)](https://github.com/kaoskinkae/AmbientLED/releases/download/v0.7.1/AmbientLED-0.7.1-App.zip) [![Драйвер](https://img.shields.io/badge/%D0%94%D1%80%D0%B0%D0%B9%D0%B2%D0%B5%D1%80-0.5.2-006a75?style=for-the-badge)](https://github.com/kaoskinkae/AmbientLED/releases/download/v0.7.1/AmbientLED-0.5.2-Kext.zip) [![Исходники](https://img.shields.io/badge/%D0%98%D1%81%D1%85%D0%BE%D0%B4%D0%BD%D0%B8%D0%BA%D0%B8-ZIP-006a75?style=for-the-badge)](https://github.com/kaoskinkae/AmbientLED/releases/download/v0.7.1/Source.zip)

[SHA-256](https://github.com/kaoskinkae/AmbientLED/releases/download/v0.7.1/SHA256SUMS) · [InsanelyMac](https://www.insanelymac.com/forum/topic/363601-ambientled-for-macos-tahoe-%E2%80%93-rgb-control-on-the-gigabyte-z390-ud-it8688e/)

## Установка

> Экспериментальная версия проверена на одной плате Gigabyte Z390 UD с процессором Intel и IT8688E. Обращение к прошивке может помешать загрузке. Сохраните рабочую EFI на другом диске.

1. Скопируйте kext в EFI/OC/Kexts на тестовой флешке и включите его в Kernel → Add.
2. Для kext 0.5.2 не нужны аргументы загрузки AmbientLED.
3. Загрузитесь с USB. Выберите язык через значок глобуса. Авторизация действует до 15 минут бездействия. Sparkle обновляет только приложение.

```sh
ioreg -r -c Z390AmbientLED -l
```

`ProbeState = IDs` · `RGBWritable = Yes` · `AmbientLEDProtocol = 2`

[VirtualSMC](https://github.com/acidanthera/VirtualSMC) · [it87](https://github.com/frankcrawford/it87/blob/master/it87.c)
