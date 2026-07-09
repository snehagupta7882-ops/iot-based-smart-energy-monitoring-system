#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// ---------------- OLED Setup ----------------
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// ---------------- Pins ----------------
const int sensorPin = 34;   // potentiometer analog input
const int greenLED  = 18;
const int redLED    = 19;
const int buzzer    = 23;

// ---------------- Variables ----------------
int sensorValue = 0;
String statusText = "";

void setup() {
  Serial.begin(115200);

  pinMode(greenLED, OUTPUT);
  pinMode(redLED, OUTPUT);
  pinMode(buzzer, OUTPUT);

  digitalWrite(greenLED, LOW);
  digitalWrite(redLED, LOW);
  digitalWrite(buzzer, LOW);

  // OLED init
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("OLED not found!");
    while (true);
  }

  // OLED welcome screen
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(8, 10);
  display.println("Smart Energy");
  display.setCursor(8, 25);
  display.println("Monitoring System");
  display.setCursor(8, 45);
  display.println("Initializing...");
  display.display();
  delay(2000);
}

void loop() {
  sensorValue = analogRead(sensorPin);

  // Reset outputs first
  digitalWrite(greenLED, LOW);
  digitalWrite(redLED, LOW);
  digitalWrite(buzzer, LOW);

  // Decide usage level
  if (sensorValue <= 1300) {
    statusText = "LOW USAGE";
    digitalWrite(greenLED, HIGH);
  }
  else if (sensorValue > 1300 && sensorValue <= 2800) {
    statusText = "NORMAL";
    digitalWrite(greenLED, HIGH);
  }
  else {
    statusText = "HIGH ALERT";
    digitalWrite(redLED, HIGH);

    digitalWrite(buzzer, HIGH);
    delay(150);
    digitalWrite(buzzer, LOW);
  }

  // Serial output
  Serial.print("Energy Value: ");
  Serial.print(sensorValue);
  Serial.print(" | Status: ");
  Serial.println(statusText);

  // OLED display
  display.clearDisplay();
  display.setTextSize(1);
  display.setCursor(10, 5);
  display.println("Energy Monitor");
  display.drawLine(0, 18, 127, 18, SSD1306_WHITE);

  display.setCursor(5, 25);
  display.print("Value: ");
  display.println(sensorValue);

  display.setCursor(5, 45);
  display.print("Status: ");
  display.println(statusText);

  display.display();

  delay(500);
}
