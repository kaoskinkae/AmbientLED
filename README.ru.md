![AmbientLED](Header.svg)

[English](README.md) · [Español](README.es.md) · [Français](README.fr.md) · [Deutsch](README.de.md) · [Italiano](README.it.md) · [Português](README.pt.md) · **Русский** · [简体中文](README.zh-Hans.md)

# AmbientLED 0.8.4 · Kext 0.5.3 · ServicioRGB 0.8.4

В окне обновлений появился ServicioRGB. Для восстановления цвета до входа установите ServicioRGB 0.8.4 с GitHub перед обновлением приложения.

Установите ServicioRGB отдельно для восстановления подсветки до входа в систему. Чтобы скрыть рыбку, отключите запуск при входе и закройте приложение с помощью ⌘Q.

[ServicioRGB-0.8.4.pkg](https://github.com/kaoskinkae/AmbientLED/releases/download/v0.8.4/ServicioRGB-0.8.4.pkg) · [Z390 UD · #9900FF · kaoskinkae + Google AI](Research/0.8.2/) · [EN / ES](https://github.com/kaoskinkae/AmbientLED/releases/tag/v0.8.4) · [ServicioRGB 0.8.3](Research/0.8.3/)

Выберите папку для config.json и восстанавливайте последний применённый профиль при открытии AmbientLED. Запуск при входе в систему необязателен. macOS может запросить права администратора. Оставьте kext 0.5.3.

Улучшено обнаружение светодиодов. Доступна последняя команда. Цвет меняется на время сеанса. Профиль BIOS сохраняется без изменений. Pasivo предназначен для диагностики. Не загружайте оба kext одновременно.

[AmbientLED.kext 0.5.3 · GitHub Releases](https://github.com/kaoskinkae/AmbientLED/releases/tag/v0.8.4)

[Estudio técnico · ES](Research/0.5.3/AmbientLED-0.5.3-Estudio.md) · [PDF · ES](Research/0.5.3/AmbientLED-0.5.3-Estudio.pdf)

> **[AmbientLED.kext 0.5.1](https://github.com/kaoskinkae/AmbientLED/releases/tag/kext-0.5.1) · Gigabyte Z390 UD · macOS Tahoe**
>
> Система загрузилась с экспериментальным kext. В IORegistry появилась метка LPCB в `Internal@0,31,0`. В разделе «Информация о системе» → PCI мост не отображался.
>
> `8086:A305` · `AmbientLEDProtocol = 2` · `RGBWritable = Yes` · [SHA-256](Testing/0.5.1/SHA256SUMS)

Управляйте лентой RGB 12 В на разъёме LED_C из macOS Tahoe. Выберите постоянный цвет или включите аппаратную смену цветов.

## Загрузки

[![Приложение](https://img.shields.io/badge/%D0%9F%D1%80%D0%B8%D0%BB%D0%BE%D0%B6%D0%B5%D0%BD%D0%B8%D0%B5-0.8.4-006a75?style=for-the-badge)](https://github.com/kaoskinkae/AmbientLED/releases/download/v0.8.4/AmbientLED-0.8.4-App.zip) [![Драйвер](https://img.shields.io/badge/%D0%94%D1%80%D0%B0%D0%B9%D0%B2%D0%B5%D1%80-0.5.3-006a75?style=for-the-badge)](https://github.com/kaoskinkae/AmbientLED/releases/download/v0.8.4/AmbientLED-0.5.3-Kext.zip) [![Исходники](https://img.shields.io/badge/%D0%98%D1%81%D1%85%D0%BE%D0%B4%D0%BD%D0%B8%D0%BA%D0%B8-ZIP-006a75?style=for-the-badge)](https://github.com/kaoskinkae/AmbientLED/releases/download/v0.8.4/Source.zip)

[SHA-256](https://github.com/kaoskinkae/AmbientLED/releases/download/v0.8.4/SHA256SUMS) · [InsanelyMac](https://www.insanelymac.com/forum/topic/363601-ambientled-for-macos-tahoe-%E2%80%93-rgb-control-on-the-gigabyte-z390-ud-it8688e/)

## Установка

> Экспериментальная версия проверена на одной плате Gigabyte Z390 UD с процессором Intel и IT8688E. Обращение к прошивке может помешать загрузке. Сохраните рабочую EFI на другом диске.

1. Скопируйте kext в EFI/OC/Kexts на тестовой флешке и включите его в Kernel → Add.
2. Для kext 0.5.3 не нужны аргументы загрузки AmbientLED.
3. Загрузитесь с USB. Выберите язык через значок глобуса. Авторизация действует до 15 минут бездействия. Sparkle обновляет только приложение.

```sh
ioreg -r -c Z390AmbientLED -l
```

`ProbeState = IDs` · `RGBWritable = Yes` · `AmbientLEDProtocol = 2`

[VirtualSMC](https://github.com/acidanthera/VirtualSMC) · [it87](https://github.com/frankcrawford/it87/blob/master/it87.c)
