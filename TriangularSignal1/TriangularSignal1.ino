#include <driver/dac.h>

const int DAC = 25; 
int semiperiodo = 50;
int voltaje = 77; 

void setup() {
}

void loop() {
  // Rampa de subida
  for (int i = 0; i <= voltaje; i++) {
    dacWrite(DAC, i);
    delayMicroseconds((semiperiodo * 1000) / voltaje);
  }
  // Rampa de bajada
  for (int i = voltaje; i >= 0; i--) {
    dacWrite(DAC, i);
    delayMicroseconds((semiperiodo * 1000) / voltaje);
  }
}
