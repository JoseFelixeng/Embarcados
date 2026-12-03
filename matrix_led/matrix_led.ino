#include <MD_Parola.h>
#include <MD_MAX72xx.h>
#include <SPI.h>

// Modelo mais comum (4 módulos 8x8 unidos em uma única placa)
#define HARDWARE_TYPE MD_MAX72XX::FC16_HW
#define MAX_DEVICES   4
#define CS_PIN        5

// Usa o SPI de hardware do ESP32 (DIN = GPIO 23, CLK = GPIO 18)
MD_Parola display = MD_Parola(HARDWARE_TYPE, CS_PIN, MAX_DEVICES);

void setup() {
  display.begin();
  display.setIntensity(4); // Brilho de 0 a 15
  //display.setInvert(true);
  display.displayClear();

  // Acende todos os 256 LEDs para verificar falhas físicas
  display.getGraphicObject()->control(MD_MAX72XX::TEST, MD_MAX72XX::ON);
  delay(1500);
  display.getGraphicObject()->control(MD_MAX72XX::TEST, MD_MAX72XX::OFF);

  display.displayText("DIP INFRAESTRUTURA!", PA_CENTER, 60, 1000, PA_SCROLL_LEFT, PA_SCROLL_LEFT);
}

void loop() {
  if (display.displayAnimate()) {
    display.displayReset();
  }
}
