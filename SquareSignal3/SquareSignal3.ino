const int dacPin = 25;

void setup() {
}
void loop() {
  // NIVEL ALTO
  // 77 valor digital de 1 V //  3275 = 4.046V para 4096 DAC 12 bits
  // para un DAC de 8 bits
  dacWrite(dacPin, 3275); 
  // Time ON 
  delay(50);    

  // NIVEL BAJO
  dacWrite(dacPin, 0);
  // Time OFF
  delay(50);       
}

