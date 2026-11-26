
#include <Arduino.h>

// ============================================
// LANTERNGUARD - HELTEC V3
// PUENTE UART <-> USB
// ============================================

// Heltec V3
// RX GPIO47 <- TX GPIO14 ESP32-S3
// TX GPIO48 -> RX GPIO15 ESP32-S3

#define UART_RX 47
#define UART_TX 48

#define BAUDIOS 115200
#define BLOQUE_PUENTE 64

uint8_t buffer[BLOQUE_PUENTE];

void transferir(Stream &origen, Stream &destino) {
  while (origen.available()) {
    size_t cantidad = 0;

    while (
      cantidad < BLOQUE_PUENTE &&
      origen.available()
    ) {
      int dato = origen.read();

      if (dato < 0) break;

      buffer[cantidad++] = (uint8_t)dato;
    }

    if (cantidad > 0) {
      destino.write(buffer, cantidad);
    }

    yield();
  }
}

void setup() {
  Serial.begin(BAUDIOS);

  Serial1.setRxBufferSize(4096);

  Serial1.begin(
    BAUDIOS,
    SERIAL_8N1,
    UART_RX,
    UART_TX
  );

  // No imprimir mensajes de depuracion
  // en USB: Python recibe JPEG binarios.
}

void loop() {
  // Python -> Heltec -> ESP32-S3
  transferir(Serial, Serial1);

  // ESP32-S3 -> Heltec -> Python
  transferir(Serial1, Serial);

  yield();
}
