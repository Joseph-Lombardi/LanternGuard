# LanternGuard

Dispositivo para monitorear linternas de cultivo de concha de abanico mediante dos cámaras, iluminación LED y un acelerómetro MPU6050. El proyecto contempla transmitir fotografías y datos de inclinación hacia una estación base y analizarlos en un aplicativo para estimar biofouling e identificar posibles daños en la malla.

## Alcance completo del proyecto

- Unidad sumergida con ESP32-S3, dos cámaras ArduCam Mega con buses SPI independientes, dos anillos LED y MPU6050.
- Unidad de superficie basada en Heltec, con comunicación hacia la estación base mediante LoRa como objetivo de integración.
- Mecanismo motorizado de descenso y recuperación para realizar inspecciones a distintas posiciones.
- Recepción y almacenamiento de imágenes y mediciones asociadas.
- Aplicativo con historial de inspecciones y análisis de imágenes para estimar cobertura de biofouling y detectar posibles roturas.

Este alcance describe la meta del proyecto. Cada versión documenta exclusivamente lo que contienen sus códigos; las funciones futuras no se consideran implementadas por aparecer aquí.

## Versiones

| Versión | Fecha de registro | Alcance del código |
| --- | --- | --- |
| [v1.0](versiones/v1.0/README.md) | 26/11/2026 | Dos cámaras VGA JPEG, LEDs, inclinación MPU6050, enlace UART con puente USB Heltec y receptor Python con JPEG y CSV. |

La numeración del repositorio comienza con el paquete `códigos 26112026.zip` entregado por el autor. No representa el inicio histórico de los ensayos del proyecto.

## Organización

Cada carpeta `versiones/vX.Y/` conserva el firmware y software correspondientes, su README de conexiones, dependencias, operación y limitaciones. Las versiones futuras se incorporarán en carpetas nuevas para conservar los estados anteriores.

Los tres archivos de código de v1.0 se conservan sin modificaciones respecto al ZIP. La librería ArduCam modificada necesaria no viene incluida en ese paquete. Consultar el README de v1.0 antes de intentar reproducir el montaje.
