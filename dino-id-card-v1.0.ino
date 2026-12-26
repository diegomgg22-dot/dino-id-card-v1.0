#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

Adafruit_SSD1306 display(128, 64, &Wire, -1);
const int BOTON = 4;
bool anterior = HIGH;

void setup() {
  Serial.begin(115200);
  pinMode(BOTON, INPUT_PULLUP);
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("No encontre la OLED");
    while (true) delay(1000);
  }

  mostrarNombre();
}

void loop() {
  bool lectura = digitalRead(BOTON);

  if (anterior == HIGH && lectura == LOW) {
    Serial.println("Clic");
  }

  anterior = lectura;
  delay(30);
}


void mostrarNombre() {
  display.clearDisplay();
  display.setTextSize(3);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(28, 20);
  display.printf("DINO");
  display.display();
}