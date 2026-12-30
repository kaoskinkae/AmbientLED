# AmbientLED · Control y persistencia RGB
## 01   ¿Qué recuerda la placa al arrancar?

El azul se mantiene al cerrar AmbientLED. Al reiniciar, la tira vuelve al ciclo multicolor. La diferencia se pudo medir desde macOS. El color visible cambió mientras los cinco ajustes de iluminación que leímos en el firmware permanecían iguales.

### Equipo y alcance

Probamos una Gigabyte Z390 UD con Super I/O ITE IT8688E, tira RGB de 12 V en LED_C, OpenCore y macOS Tahoe sobre Intel. El informe del 11 de diciembre identificaba la BIOS F8. Para el análisis estático usamos una imagen F8 de referencia. Los resultados corresponden a esta placa y configuración.

### Tres fuentes de evidencia

La observación de la tira permite saber qué efecto aparece y cuándo cambia. IORegistry permite comprobar qué controlador se cargó y qué orden aceptó. La lectura de Setup permite comparar el perfil registrado entre arranques. Cada fuente responde a una pregunta distinta.

La inspección de la aplicación de Windows y del firmware explica cómo podrían relacionarse esas observaciones. Una rama encontrada en un archivo puede quedar sin ejecutar en el equipo. Identificamos por separado los resultados físicos, los ensayos de software y las hipótesis.

### Resultado de la versión 0.5.3

El kext permite elegir un color fijo, apagar la tira o activar el ciclo de colores durante la sesión. Mejora la identificación al arrancar y permite consultar la última orden aceptada. La aplicación se mantiene en 0.7.2.

> El controlador no escribe el perfil de la BIOS. El efecto que aparece antes de OpenCore puede diferir del último elegido en macOS.

## 02   Del conector LED_C a macOS

### Identificación de la placa

El puente LPC Intel aparece como 8086:A305 en la configuración estudiada. IORegistry llegó a mostrar LPCB en Internal@0,31,0 aunque Información del Sistema omitía el puente en la lista PCI. Esa lista por sí sola no indica si el control RGB está disponible.

La aplicación entrega una orden al servicio Z390AmbientLED. El kext comprueba los identificadores de la placa y de iluminación antes de habilitar el control. Encontrar sensores del IT8688E en Tahoe resulta insuficiente para autorizar el RGB.

### Qué cambia en el controlador

Con SIVId 0x40040607, el controlador consulta el identificador LED. Si la lectura devuelve cero, espera 50 ms y vuelve a consultar. Si sigue a cero, espera otros 150 ms antes del último intento. Las esperas se hacen fuera del bloqueo de acceso al chip.

Una respuesta distinta de cero termina la búsqueda. Solo LedId 0x0143104F junto con el SIVId esperado habilita RGBWritable. NoLID indica ausencia de respuesta válida y OtherLED identifica una respuesta diferente. El protocolo de la aplicación sigue siendo 2.

### Convivencia con SMCSuperIO

El controlador conserva las comprobaciones del servicio vecino y del dispositivo lógico seleccionado. Evita operaciones redundantes sobre el chip. Son medidas parciales porque otro controlador puede acceder al mismo recurso sin compartir el bloqueo.

> LedProbeAttempts cuenta las consultas. Un valor de 1 en una prueba correcta significa que el equipo respondió a la primera. Ese arranque no ejercitó la recuperación por reintentos.

## 03   Las pruebas de encendido y cierre

### 29 de diciembre de 2026

Con las versiones 0.5.1 y 0.5.2 se observó que el multicolor aplicado en macOS volvía a blanco. En algunos ciclos el cambio se veía ya al apagar, antes del siguiente arranque de OpenCore. Probar una versión anterior no recuperó por sí solo el comportamiento esperado.

Después de seleccionar el ciclo de color en Windows, la tira arrancó en multicolor. Reiniciamos desde macOS sin cambiar nada y se conservó. Al elegir verde fijo en macOS y volver a arrancar, reapareció el multicolor.

Al apagar con alimentación conectada también volvió el multicolor. Hubo un reinicio anómalo durante esa prueba y se excluye como ensayo limpio. La fuente ya se había sustituido. Con la nueva fuente se observaron tanto el blanco como la recuperación del ciclo. No se aisló una causa eléctrica.

### 30 de diciembre de 2026

Tras un arranque con NoLID en la 0.5.2 se ensayó la 0.5.3d1. En dos arranques obtuvo identificación al primer intento. Se compararon cuatro momentos con el mismo equipo y el mismo perfil inicial.

Antes del cambio se veía multicolor. Al aplicar azul se veía azul. Tras salir de la aplicación seguía azul. Al reiniciar volvió el multicolor. Las cuatro lecturas de los cinco campos de Setup coincidieron. Con la 0.5.3d2 también se observó azul después del cierre.

> Cerrar la aplicación y reiniciar el equipo son pruebas distintas. El azul permaneció sin la aplicación abierta, pero el perfil de arranque seguía indicando ciclo de colores.

## 04   Los cinco ajustes del perfil

### Lectura desde macOS

El 29 de diciembre a las 22:58 se obtuvo una lectura de Setup de 5.895 bytes. El tamaño coincidía con la estructura de referencia F8. Repetimos la consulta y comparamos solo los cinco campos de iluminación. El informe omite el resto de la configuración.

### Perfil leído y objetivo de comparación

RGB Fusion ocupa un byte. Se leyó 2, que corresponde al ciclo de color. Para el azul fijo del modelo se espera 3.

LED Hue y LED2 Hue ocupan cuatro bytes cada uno. Ambos contenían #2943FF en los 24 bits de color. Para el ejemplo de azul puro se espera #0000FF en los dos. En modo ciclo, el tono almacenado no describe cada color instantáneo de la tira.

El indicador de funcionamiento ocupa un byte y valía 1. El de reposo, hibernación y apagado ocupa otro y valía 0. Ambos se mantendrían en el ejemplo. Apagar la luz durante el reposo es compatible con recuperar el efecto al encender.

### Qué significa la diferencia

Cambiar al perfil azul del modelo afecta a tres campos que abarcan nueve bytes. La suma de sus tamaños no indica cuántos bits cambian ni la cantidad física de memoria escrita. El perfil azul es una predicción para comparar lecturas futuras.

Los valores estándar de los formularios F8 describen color fijo #FFD800 con indicadores 1 y 0. Esa referencia tampoco explica el blanco observado. Queda abierta la causa de ese estado.

> La coincidencia entre lecturas explica por qué vuelve el ciclo. No demuestra qué componente conserva el perfil tras retirar la alimentación de red.

## 05   Qué hace AmbientLED en Windows

### Aplicación B26.1006.1

En AmbLED.exe se localizaron referencias a SaveLedSetting al cerrar la ventana y al terminar la sesión. El programa puede intentar guardar antes de decidir si oculta la ventana en modo Beat. Al iniciar, una rama compara el arranque actual con el anterior y puede sustituir el modo local por el leído.

La numeración cambia entre capas. AudioLedMode 6 se traduce al valor 2 de RGB Fusion. Los 24 bits inferiores de TrueColor y TrueColor1 coincidieron con los dos tonos leídos en Setup. La interfaz usa AARRGGBB y descarta el alfa al preparar el color. El formato lógico de macOS también es RRGGBB.

### La ruta observada en cled.dll

Las llamadas directas de preparación corresponden al modo, la alimentación y los dos tonos. La operación final es SetFunction. En la copia examinada, las salidas normales distinguen éxito con cero y fallo con 4317. Varias causas comparten el código de error.

La aplicación descarta resultados individuales de preparación. Por ello, un resultado final favorable aislado sería insuficiente para confirmar que los cuatro valores estaban presentes. Haría falta comparar una lectura posterior con el perfil solicitado y observar el siguiente arranque.

### Segunda biblioteca

SMBCtrl.dll ofrece funciones de modo, color, alimentación y SaveToBios. Las importaciones existen, pero en los cuerpos administrados inspeccionados no se encontraron llamadas directas a esa segunda familia. Hay coincidencias de preparación con SetFunction y queda un dato dinámico sin verificar.

> El análisis de las DLL identifica una vía probable de guardado. No se registró la ejecución de esa llamada en Windows ni se reprodujo desde el kext.

## 06   Rutas que se comprobaron

### Control inmediato y servicios de Windows

La rama Pch_D22_Ctrl estudiada toma una decisión binaria. No encontramos en ella el envío de los tonos ni una llamada directa al guardado. Los usos observados de SMBMutex alternan dos estados y son compatibles con coordinación entre procesos.

Las consultas WMI literales de la aplicación trataban el arranque y preferencias de AppCenter. El catálogo WMI de la placa y las referencias ACPI revisadas no acreditaron una operación de guardado RGB utilizable desde macOS.

### Tablas y mapas de memoria

Se compararon las referencias a EasyTuneSetupAddress, la plantilla $EZSETUP de F8, el mapa EFI, las regiones publicadas por macOS y siete referencias dinámicas de SSDT-2. Una plantilla estática permite reconocer una estructura. Falta demostrar dónde está la copia activa y si es válida durante una sesión de Tahoe.

Los rangos declarados, la información de arranque y las búsquedas en datos accesibles no permitieron validar la tabla activa completa. La lectura de los cinco valores de Setup sí fue posible de forma independiente. Leerlos no concede una operación segura de modificación.

### Formularios y SDK

Los formularios IFR de F8 permiten relacionar selectores, tamaños y valores estándar. La visibilidad condicionada del menú RGB Fusion no aportó un método específico de guardado. El paquete original del SDK B19.0311.1 devolvió HTTP 403. El adaptador público de GLedAPI se usó solo como referencia secundaria.

> Una búsqueda sin resultados delimita los archivos y rutas revisados. Quedan posibles llamadas indirectas y diferencias entre versiones de firmware.

## 07   Qué reveló el firmware F8

### Corrección de una hipótesis

El nombre IT8688LedDxe sugería que el módulo restauraba el color. Al comparar las primeras 40 instrucciones normalizadas con GbtCustomizeButtonDxe, ambas secuencias coincidieron. Retiramos la atribución inicial. Los destinos indirectos y los datos pueden diferir.

IT8688LedSmm contiene una consulta compatible con Setup y una comparación del indicador de reposo. En GenericComponentDxeEntry se identificaron cinco lecturas con anchos de 1, 4, 4, 1 y 1 bytes. Coinciden con los campos de los formularios.

### Relación entre los campos y el guardado

En GenericComponentSmmEntry se identificó un recorrido de 29 descriptores. Cinco coinciden en posición y anchura con la iluminación. Cuatro corresponden a los ajustes preparados por SaveLedSetting y el quinto a reposo. Los otros 24 quedan fuera del intervalo de iluminación.

La lectura y la solicitud condicional de guardado observadas comparten un búfer. La longitud inicial de lectura procede de un dato almacenado, detalle que una primera búsqueda de constantes inmediatas había omitido. La solicitud de guardado abarca la estructura de 5.895 bytes.

### Decisión de ingeniería

El firmware parece poder seleccionar campos antes de guardar el conjunto. No hemos probado que preserve todos los demás ajustes, que no haya cambios pendientes o que esta ruta concreta se ejecute en el equipo. Tampoco se verificó la tabla activa.

> La versión 0.5.3 deja Setup intacto. Escribir la estructura completa para cambiar tres campos supondría asumir que todos los demás datos son correctos.

## 08   Verificación y uso de la versión

### Pruebas que se pueden repetir

En Source.zip, dentro de Driver, el comando sh compilar.sh color genera el kext para Intel. Test.cpp, ColorTest.cpp y RetryTest.cpp se compilan por separado con C++17. Los tres ejecutables superaron las pruebas. Los reintentos se evaluaron por simulación.

También pasaron 47 pruebas de análisis en Python y los ensayos C++ de perfil, verificación e integración. Estos últimos pertenecen al estudio local. Las capturas privadas y los binarios de terceros se excluyen del paquete público.

La variante probada en la placa fue 0.5.3d2. Al compilar 0.5.3 se comparó la sección de instrucciones __TEXT,__text de ambos binarios. Coincidió. Cambiaron los datos de versión. Queda pendiente arrancar el paquete final con su nueva etiqueta.

### Instalación y diagnóstico

Conserva una EFI funcional. Prueba primero en USB. Sustituye AmbientLED.kext en EFI/OC/Kexts y comprueba su entrada en Kernel > Add. No cargues simultáneamente la variante Pasivo. Sparkle actualiza la aplicación y la sustitución del kext es manual.

Consulta ioreg -r -c Z390AmbientLED -l y comprueba RGBWritable, ProbeState y LedProbeAttempts. AmbientLastSessionCommand puede faltar al inicio. El valor 0 indica apagado, 0x1000000 indica ciclo y el resto representa RGB de 24 bits. La propiedad registra una orden, no mide la luz.

### Fuentes y criterio de éxito

Referencias del estudio en la edición web. Para acreditar persistencia haría falta leer el perfil nuevo, verlo antes de OpenCore y repetir el arranque sin que la aplicación vuelva a aplicar el color. La recuperación de sesión no cumple ese criterio.
### Referencias enlazadas

[Gigabyte Z390 UD F8](https://download.gigabyte.com/FileList/BIOS/mb_bios_z390-ud_f8_n.zip?v=7ccee8ca4105b19cd8f79f212e59e002) · [UEFI 2.11](https://uefi.org/specs/UEFI/2.11/04_EFI_System_Table.html) · [EDK II IFR](https://github.com/tianocore/edk2/blob/master/MdePkg/Include/Uefi/UefiInternalFormRepresentation.h) · [Apple XNU](https://github.com/apple-oss-distributions/xnu/blob/main/osfmk/i386/i386_vm_init.c) · [OpenCore](https://github.com/acidanthera/OpenCorePkg/blob/master/Library/OcMainLib/OpenCoreMisc.c#L143-L233) · [GLedAPI](https://github.com/tylerszabo/RGB-Fusion-Tool/blob/master/GLedApiDotNet/Raw/GLedAPIv1_0_0Impl.cs)
