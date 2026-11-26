# v1.0 — Dos cámaras, MPU6050 y puente UART/USB

Registro: 26/11/2026. Fuente: `códigos 26112026.zip`, proporcionado por el autor como punto de partida del repositorio. Los tres códigos originales se preservan byte por byte.

## Hasta dónde llega esta versión

- Captura secuencial de dos imágenes VGA (640 × 480) en JPEG al recibir `F` seguido de salto de línea.
- Iluminación blanca mediante dos anillos de 8 LEDs, brillo configurado en 128/255.
- Lectura del acelerómetro MPU6050 y cálculo de roll y pitch en grados antes de capturar las imágenes.
- Respuesta por el canal solicitante: USB directo del ESP32-S3 o UART hacia el Heltec.
- Heltec V3 utilizado como puente bidireccional UART/USB hacia la computadora.
- Python solicita una pareja de fotos por ENTER, conserva numeración entre ejecuciones y registra inclinación, fecha y nombres de las fotos en CSV.

**No implementa transmisión por radio LoRa.** Aunque los nombres originales incluyen `lora`, el firmware Heltec solo utiliza `Arduino.h` y transfiere bytes entre `Serial` y `Serial1`. Tampoco incluye motor, pantalla OLED, captura periódica automática, aplicación gráfica ni modelo de análisis de biofouling o roturas.

## Archivos

| Archivo | Uso |
| --- | --- |
| `firmware/esp32_sumergido_conect_lora/esp32_sumergido_conect_lora.ino` | ESP32-S3: cámaras, LEDs, MPU6050 y comandos seriales. |
| `firmware/lora_flotante/lora_flotante.ino` | Heltec V3: puente UART/USB sin mensajes de depuración. |
| `receptor/recibir_foto.py` | Recepción y almacenamiento local. |
| `receptor/requirements.txt` | Dependencia Python. |

Cada sketch está dentro de una carpeta de igual nombre para su apertura en Arduino IDE.

## Componentes y conexiones

ESP32-S3, dos ArduCam Mega, dos anillos WS2812 de 8 LEDs, MPU6050, Heltec V3 y computadora con Python. El modelo Heltec V3 es el indicado por este código; no se asume validación automática en V4.

### Cámaras y periféricos en el ESP32-S3

| Componente | Señal | GPIO |
| --- | --- | --- |
| Cámara 1 / FSPI | SCK | 12 |
| Cámara 1 / FSPI | MISO | 13 |
| Cámara 1 / FSPI | MOSI | 11 |
| Cámara 1 / FSPI | CS | 10 |
| Cámara 2 / HSPI | SCK | 16 |
| Cámara 2 / HSPI | MISO | 17 |
| Cámara 2 / HSPI | MOSI | 18 |
| Cámara 2 / HSPI | CS | 21 |
| Anillo LED 1 | Datos | 4 |
| Anillo LED 2 | Datos | 5 |
| MPU6050 | SDA | 8 |
| MPU6050 | SCL | 7 |
| UART hacia Heltec | TX | 14 |
| UART desde Heltec | RX | 15 |

Los pines SPI se toman de los comentarios del sketch entregado. Solo CS se pasa explícitamente al constructor de ArduCam: la asignación efectiva de los buses depende de la librería modificada, ausente en el ZIP. Debe verificarse esa librería antes del montaje. No reutilizar otra distribución de cámara 2 que ocupe GPIO14/15: aquí se usan para UART.

### Enlace entre placas

| ESP32-S3 | Heltec V3 | Función |
| --- | --- | --- |
| TX GPIO14 | RX GPIO47 | Imágenes y datos hacia la computadora |
| RX GPIO15 | TX GPIO48 | Comandos hacia el ESP32-S3 |
| GND | GND | Referencia común |

UART: 115200 baudios, 8 bits, sin paridad, un bit de parada (8N1). Heltec usa un búfer RX de 4096 bytes y bloques de transferencia de 64 bytes. Conectar el USB del Heltec a la computadora en el modo puente. El código también admite USB directo al ESP32-S3.

### Alimentación

El paquete no incluye esquema eléctrico ni especificaciones verificables de fuentes, tensiones de alimentación de módulos o consumo total. No se deducen de los GPIO. Usar alimentación adecuada a cada módulo y señales UART de lógica de 3,3 V, con tierra común; no aplicar 5 V a los GPIO. La tabla anterior documenta señales, no sustituye un esquema de alimentación validado.

## Dependencias

### Arduino

- Soporte de placas ESP32 en Arduino IDE (versión exacta no consignada en el paquete).
- `Arducam_Mega` **modificada para dos buses SPI independientes**. No viene incluida: la librería estándar no debe asumirse equivalente.
- `Adafruit_NeoPixel`.
- `Arduino.h`, `Wire.h` y `math.h`, disponibles con el entorno correspondiente.

El MPU6050 se controla directamente por I2C: no requiere `Adafruit_MPU6050` en esta versión. Dirección 0x68, I2C a 100 kHz, rango configurado ±2 g y factor 16384 cuentas/g. Se calculan ángulos con aceleración; no se utiliza el giroscopio ni fusión de sensores, y el movimiento puede afectar la estimación.

### Python

Python 3 y `pyserial`; los demás módulos pertenecen a la biblioteca estándar. El ZIP no fija versiones de Python ni pyserial.

```bash
python -m pip install -r requirements.txt
```

## Puesta en marcha

1. Instalar y verificar la librería ArduCam dual SPI con los pines documentados.
2. Abrir cada sketch en Arduino IDE, seleccionar su placa y puerto correspondientes y cargarlo.
3. Realizar las conexiones UART cruzadas y GND común, con alimentación adecuada.
4. Cerrar el monitor serial y otros programas que ocupen el puerto.
5. En `receptor/recibir_foto.py`, cambiar `PUERTO = "COM9"` al puerto real del Heltec; para USB directo, utilizar el del ESP32-S3.
6. Desde la carpeta `receptor`, ejecutar `python recibir_foto.py`.
7. Si no llega `READY`, reiniciar la unidad ESP32-S3 mientras Python espera: el programa espera hasta 30 segundos y `READY` solo se emite al arrancar las cámaras. Abrir el puerto del Heltec no garantiza reiniciar el ESP32-S3 remoto.
8. Presionar ENTER para una captura o `S` para salir.

## Secuencia y protocolo

Al inicio se anuncia `READY` cuando ambas cámaras están listas. El comando `F\n` inicia la lectura de inclinación; enciende ambos anillos, espera 500 ms, captura y transmite la cámara 1, espera otros 500 ms y captura la cámara 2. Los LEDs se apagan tras la segunda captura, antes de transmitir su imagen.

```text
PC -> unidad: F\n
unidad -> PC: JPEG 1 <cantidad_bytes>\r\n
unidad -> PC: <exactamente cantidad_bytes de JPEG binario>
unidad -> PC: END 1\r\n
unidad -> PC: JPEG 2 <cantidad_bytes>\r\n
unidad -> PC: <exactamente cantidad_bytes de JPEG binario>
unidad -> PC: END 2\r\n
unidad -> PC: IMU <roll> <pitch>\r\n
unidad -> PC: DONE\r\n
```

El límite por imagen es 2 000 000 bytes. El ESP32 lee bloques de hasta 128 bytes. La longitud del encabezado delimita el contenido binario; no debe tratarse como líneas de texto. Si falla la inclinación, el firmware emite `IMU ERROR` en lugar de valores.

## Resultados guardados

Se crea `imagenes/` en el directorio desde el que se ejecuta Python:

- `camara1_0001.jpg` y `camara2_0001.jpg`, con numeración creciente según las imágenes existentes.
- `mediciones_mpu6050.csv`: `numero_captura`, `fecha_hora`, `roll_grados`, `pitch_grados`, `camara1`, `camara2`.
- `camaraN_XXXX_invalida.bin` cuando no se encuentran marcadores JPEG válidos.

La fecha es la hora local de la computadora al guardar el CSV, no una marca temporal de adquisición del sensor. Las fotografías se abren en modo exclusivo para no sobrescribir JPEG existentes. Python recorta los bytes fuera de los marcadores JPEG SOI/EOI; esto no constituye una validación completa de decodificación.

## Limitaciones y problemas identificados

1. **Librería faltante:** el ZIP no contiene la implementación dual SPI requerida; no se puede reproducir ni compilar de forma completa únicamente con estos tres archivos.
2. **Manejo de `IMU ERROR`:** en Python, `startswith("IMU ")` se evalúa antes de `elif confirmacion == "IMU ERROR"`. Por ello, `IMU ERROR` entra en la primera rama y genera una excepción por longitud inválida. Las fotos pueden haberse guardado, pero no se registra el CSV de esa captura. Se conserva este comportamiento original; una corrección corresponde a una versión posterior.
3. **Inicio:** `READY` solo aparece al arrancar; reiniciar únicamente el Heltec puede dejar a Python esperando.
4. **Captura secuencial:** las fotos no son simultáneas y la lectura MPU6050 ocurre antes de ambas.
5. **Recuperación manual:** ante errores de recepción, el receptor pide reiniciar ESP32 y Python. No hay reintentos, ACK, checksum de aplicación ni recuperación de flujo implementados.
6. **Archivos parciales:** si falla la segunda foto o la IMU, puede quedar una primera foto o una pareja sin fila CSV.
7. **Validación:** se revisó el código y su sintaxis Python; no se realizó compilación Arduino ni ensayo físico en esta revisión. El registro conserva el paquete aportado por el autor y no certifica pruebas adicionales.
