#include <Arduino.h>

// Pines de la ESP32
#define BOTON_PIN 4    // Botón de entrada
#define BOMBA_PIN 15   // Pin de la bomba (puede ser un relé)

// Variables
bool bombaActiva = false;
unsigned long ultimoTiempo = 0;
const unsigned long debounce = 50;

void setup() {
  Serial.begin(115200);
  delay(2000);
  
  Serial.println("=== Control de Bomba ESP32 ===");
  
  // Configurar pines
  pinMode(BOTON_PIN, INPUT_PULLUP);
  pinMode(BOMBA_PIN, OUTPUT);
  
  // Bomba apagada al inicio
  digitalWrite(BOMBA_PIN, LOW);
  Serial.println("Bomba: APAGADA");
}

void loop() {
  // Leer botón
  if (digitalRead(BOTON_PIN) == LOW) {
    if (millis() - ultimoTiempo > debounce) {
      // Cambiar estado de la bomba
      bombaActiva = !bombaActiva;
      digitalWrite(BOMBA_PIN, bombaActiva ? HIGH : LOW);
      
      Serial.print("Bomba: ");
      Serial.println(bombaActiva ? "ENCENDIDA" : "APAGADA");
      
      ultimoTiempo = millis();
      
      // Esperar a que se suelte el botón
      while (digitalRead(BOTON_PIN) == LOW) {
        delay(10);
      }
      delay(50);
    }
  }
  
  delay(20);
}
