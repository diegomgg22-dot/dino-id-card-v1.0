#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

Adafruit_SSD1306 display(128, 64, &Wire, -1);

const int BOTON = 4;
bool anterior = HIGH;
const int TOTAL = 4;
int pantalla = 0;

const char* QR[25] = {
  "1111111010011010001111111",
  "1000001011100001101000001",
  "1011101011010100101011101",
  "1011101001111000101011101",
  "1011101010010101101011101",
  "1000001001001100001000001",
  "1111111010101010101111111",
  "0000000000111111100000000",
  "1001111111110111010010111",
  "1110110100100010101111100",
  "1101111110111111001110001",
  "0000000011100001000101110",
  "0110001000111110110011110",
  "1001000001100010110011000",
  "1100111101011110111001000",
  "1010010010110000110110111",
  "1011111011000110111110111",
  "0000000010011011100011000",
  "1111111010010110101010110",
  "1000001011101010100011101",
  "1011101010001001111110101",
  "1011101011000101011000111",
  "1011101000101110111001111",
  "1000001000000000001011010",
  "1111111010101110011111011",
};

void setup() {
  Serial.begin(115200);
  pinMode(BOTON, INPUT_PULLUP);
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("No encontre la OLED");
    while (true) delay(1000);
  }

  mostrarNombre();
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
  if (pantalla == 3 ){
      mostrarQR();
  }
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
void mostrarQR() {
  display.clearDisplay();
  display.fillRect(32, 0, 64, 64, SSD1306_WHITE);  // fondo blanco

  for (int fila = 0; fila < 25; fila++) {
    for (int col = 0; col < 25; col++) {
      if (QR[fila][col] == '1') {
  display.fillRect(39 + col * 2, 7 + fila * 2, 2, 2, SSD1306_BLACK);
};
}
    }


  display.display();
}


