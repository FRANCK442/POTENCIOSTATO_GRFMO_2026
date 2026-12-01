#include <SPI.h>

// Único pin CS para el ADC (MCP3208)
const int pinCSADC = 10; 

// Pin CS para el DAC
const int pinCSDAC = 8; 

// Pin de entrada digital para el Switch selector de modo
const int pinSelectorModo = 7;

// Pines de selección de modo
const int pinModoPotGal = 9;

// PINES PARA LEDS INDICADORES
const int pinLedEnc = 6;  // LED indicador de funcionamiento/encendido
const int pinLedPot = 5;        // LED para modo Potenciostato
const int pinLedGal = 4;        // LED para modo Galvanostato

// Voltaje de referencia del MCP3208
const float VREFADC = 5.06;
// Constante de calibración VREF en Proteus
const float VREF = 2.493; 

void setup() {
  Serial.begin(115200);
  // Configuración del pin de entrada para el Switch (con Pull-Up interna)
  pinMode(pinSelectorModo, INPUT_PULLUP);

  // Configuración de CS del ADC
  pinMode(pinCSADC, OUTPUT);
  digitalWrite(pinCSADC, HIGH);

  // Configuración de CS del DAC
  pinMode(pinCSDAC, OUTPUT);
  digitalWrite(pinCSDAC, HIGH);

  // Configuración de pin de salida para modo POT o GAL
  pinMode(pinModoPotGal, OUTPUT);

  // CONFIGURACIÓN DE PINES DE LEDS
  pinMode(pinLedEnc, OUTPUT);
  pinMode(pinLedPot, OUTPUT);
  pinMode(pinLedGal, OUTPUT);

  // Encendemos el LED de funcionamiento general desde el arranque
  digitalWrite(pinLedEnc, HIGH);

  // Inicialización del bus SPI
  SPI.begin();
}

// Función para enviar datos analogicos al MCP4921
void enviaraDAC(uint16_t valorDAC) {
  unsigned long inicio = micros();
  valorDAC = constrain(valorDAC, 0, 4095);
  uint16_t trama = 0x3000 | valorDAC;

  SPI.beginTransaction(SPISettings(5000000, MSBFIRST, SPI_MODE0));
  digitalWrite(pinCSDAC, LOW);
  SPI.transfer16(trama);
  digitalWrite(pinCSDAC, HIGH);
  SPI.endTransaction();
  unsigned long fin = micros();
  unsigned long duracion=fin-inicio;
  //Serial.print("Tiempo: ");
  //Serial.print(duracion);
  //Serial.println(" us");
}

// Función para leer cualquier canal del MCP3208
uint16_t leerMCP3208(int pinCS, uint8_t canal) {
  canal = constrain(canal, 0, 7);

  uint8_t byteComando1 = 0x06 | ((canal & 0x04) >> 2);
  uint8_t byteComando2 = (canal & 0x03) << 6;

  SPI.beginTransaction(SPISettings(1000000, MSBFIRST, SPI_MODE0));
  digitalWrite(pinCS, LOW);

  SPI.transfer(byteComando1);
  uint8_t byteAlto = SPI.transfer(byteComando2);
  uint8_t byteBajo = SPI.transfer(0x00);

  digitalWrite(pinCS, HIGH);
  SPI.endTransaction();

  return ((uint16_t)(byteAlto & 0x0F) << 8) | byteBajo;
}

void loop() {

  // INDICADOR DE FUNCIONAMIENTO (LEDENC) 
  // Hace un parpadeo rápido en cada ciclo para mostrar activamente que el loop se está ejecutando
  digitalWrite(pinLedEnc, LOW);
  delay(50);
  digitalWrite(pinLedEnc, HIGH);

  // Lectura del switch físico en el Pin 7:
  // Con INPUT_PULLUP: LOW = Switch cerrado a GND (Galvanostato)
  //                   HIGH = Switch abierto (Potenciostato)
  //bool modoGalvanostato = (digitalRead(pinSelectorModo) == LOW);

  // if (modoGalvanostato) {
  //   digitalWrite(pinModoPotGal, HIGH); // Saca 5V continuos para Galvanostato
  //   // ESTADO DE LEDS DE MODO
  //   digitalWrite(pinLedGal, HIGH);     // Enciende LED Galvanostato
  //   digitalWrite(pinLedPot, LOW);      // Apaga LED Potenciostato
  //   uint16_t codigoDAC = 3275;         // 819 = 1V (-1.5mA en modo galvanostato)
  //   enviaraDAC(codigoDAC);
  //   Serial.println(F("--- MODO ACTUAL: GALVANOSTATO ---"));
  // } 
  // else {
  //   
  // }
  digitalWrite(pinModoPotGal, LOW);  // Saca 0V continuos para Potenciostato
  // ESTADO DE LEDS DE MODO
  digitalWrite(pinLedPot, HIGH);     // Enciende LED Potenciostato
  digitalWrite(pinLedGal, LOW);      // Apaga LED Galvanostato
  //uint16_t codigoDAC = 3275;         // 3275 = 4.046V en modo potenciostato     3684 = 4.551V     2867 = 3.542V     2457 = 3.035V       2048 = 2.530V      1638 = 2.024V      1228 = 1.517V      818 = 1.011V     408 = 0.504V
  // 2631 = 3.250V      3036 = 3.751V
  // NIVEL ALTO
  // 3275 = 4.046V para 4096 DAC 12 bits
  float codigoDAC = 3275; 
  // Time ON 
  // Rampa de subida
  float delay_micro=200.0*1000.0;
  delay_micro=delay_micro/(codigoDAC-float(2048));
  Serial.println(delay_micro);
  delay_micro=delay_micro-26.0;
  //Serial.println(delay_micro);

  for (int i = 2048; i <= codigoDAC; i++) {
    enviaraDAC(i);
    delayMicroseconds(delay_micro);
  }
  Serial.println(F("--- MODO ACTUAL: POTENCIOSTATO ---"));


  // LECTURA DE Vmeasure -> CANAL 0 (CH0)
  // -------------------------------------------------------------
  uint16_t codigoV = leerMCP3208(pinCSADC, 0); // Canal 0
  float vMeasure = ((float)codigoV * VREFADC) / 4096.0;

  Serial.print(F("CH0 (V) Codigo: ")); Serial.print(codigoV);
  Serial.print(F(" | V_MEASURE: ")); Serial.println(vMeasure, 4);

  // NIVEL BAJO
  // Time OFF
  // Rampa de bajada
  for (int i = codigoDAC; i >= 2048; i--) {
    enviaraDAC(i);
    delayMicroseconds(delay_micro);
  }
  Serial.println(F("--- MODO ACTUAL: POTENCIOSTATO ---"));
  // -------------------------------------------------------------
  // LECTURA DE Vmeasure -> CANAL 0 (CH0)
  // -------------------------------------------------------------
  codigoV = leerMCP3208(pinCSADC, 0); // Canal 0
  vMeasure = ((float)codigoV * VREFADC) / 4096.0;

  Serial.print(F("CH0 (V) Codigo: ")); Serial.print(codigoV);
  Serial.print(F(" | V_MEASURE: ")); Serial.println(vMeasure, 4);

  
  

  // -------------------------------------------------------------
  // LECTURA DE Imeasure -> CANAL 1 (CH1)
  // -------------------------------------------------------------
  uint16_t codigoI = leerMCP3208(pinCSADC, 1); // Canal 1
  float vInI = ((float)codigoI * VREFADC) / 4096.0;
  float iMeasure = (vInI - VREF) / (10.0 * 10.0); 

  Serial.print(F("CH1 (I) Codigo: ")); Serial.print(codigoI);
  Serial.print(F(" | I_MEASURE: ")); Serial.println(iMeasure, 4);
  Serial.println(" ");

  delay(1000);
}