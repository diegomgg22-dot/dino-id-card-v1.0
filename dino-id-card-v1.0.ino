#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

Adafruit_SSD1306 display(128, 64, &Wire, -1);

const int BOTON = 4;
bool anterior = HIGH;
const int TOTAL = 3;
int pantalla = 0;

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
     pantalla = (pantalla + 1) % TOTAL;
     dibujar();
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

void mostrarHobbies() {
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);
  display.setCursor (0,0);
  display.drawLine(0, 12, 127, 12, SSD1306_WHITE);
  display.println("HOBBIES");
  display.setCursor (0,16);
  display.println("Robotics");
  display.println("Linux Ricing");
  display.println("Anime & Manga");
  display.println("Gym");
  display.println("3D Printing");
  display.println("Gaming");
  display.display();
}
void mostrarID() {
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);
  display.setCursor (31,0);
  display.println("ENGINEER ID");
  display.drawLine(0, 12, 127, 12, SSD1306_WHITE);
  display.setCursor (0,18);
  display.println("Mechatronics Engineer");
  display.println("in Training");
  display.setCursor (0,40);
  display.println("Quantum Force #8740");
  display.setCursor (0,54);
  display.println("Dreamer-Builder-Maker");

  display.display();
}
void dibujar() {
  if (pantalla == 0) {
    mostrarNombre();
  }
  if (pantalla == 1) {
      mostrarID();
    }
  if (pantalla == 2) {
      mostrarHobbies();
  }
  }

