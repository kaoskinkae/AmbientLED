![AmbientLED by kaoskinkae](Header.svg)

# AmbientLED · RGB desde macOS Tahoe

Tras años arrancando Windows para cambiar el color de la tira, por fin pude hacerlo desde macOS. La primera prueba duró tres segundos. La tira se puso roja y volvió al multicolor. Ahora puedo elegir el color en una ventana de SwiftUI.

**Versión experimental para Gigabyte Z390 UD · Intel · IT8688E · LED_C RGB de 12 V.** Probada en un equipo con Tahoe 26.7.5 y OpenCore. Proyecto independiente de kaoskinkae.

[Descargar aplicación 0.4.1](AmbientLED-0.4.1-App.zip?raw=1) · [Descargar kext 0.4.0](AmbientLED-0.4.0-Kext.zip?raw=1) · [SHA-256](SHA256SUMS)

## Prueba en USB

El kext experimental accede al firmware y al Super I/O. Puede bloquear el arranque o interferir con otros controladores. Usa una copia de OpenCore en un USB y conserva un arranque alternativo. No se ha verificado en otras placas. Los binarios no están notarizados.

1. Descomprime AmbientLED.kext en EFI/OC/Kexts del USB. Añádelo a Kernel → Add y activa la entrada.
2. Añade `z390ledprobe=1` a los boot-args existentes de la copia. Arranca Tahoe desde ese OpenCore.
3. Abre AmbientLED.app, elige un color y pulsa «Aplicar a la tira». macOS solicita autorización en cada cambio.
4. Selecciona Multicolor para recuperar el efecto automático. Para retirar el controlador, arranca con la EFI original.

Se han confirmado físicamente rojo, verde y multicolor. El apagado usa RGB cero y queda pendiente de verificación visual. La app 0.4.1 incorpora el pez luminoso y mantiene el control de la 0.4.0.

## Build

Extract [Codigo.zip](Codigo.zip?raw=1). On Intel macOS with the Tahoe SDK, run `sh build.sh`. The app uses SwiftUI and a privileged one-shot helper. The driver accepts fixed RGB or hardware cycling only after matching the board profile. No EFI or Windows binaries are included.

Firmware query reference: [it87](https://github.com/frankcrawford/it87/blob/master/it87.c).
