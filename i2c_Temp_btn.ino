#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// I2C Addresses
const int LM75_ADDR = 0x48;
const int LCD_ADDR = 0x27;

// Pin Definitions
const int BUTTON_PIN = 2; // Connect button between Pin 2 and GND

// Initialize LCD
LiquidCrystal_I2C lcd(LCD_ADDR, 16, 2);

// Sensor & Stats Variables
float tempMin = 100.0, tempMax = -100.0, tempSum = 0, currentTemp = 0, tempAvg = 0;
unsigned long sampleCount = 0;

// Button & Display State Logic
int displayMode = 0;       // 0: Live, 1: Min, 2: Max, 3: Avg
bool lastButtonState = HIGH; 
unsigned long lastUpdate = 0;

void setup() {
  Wire.begin();
  lcd.init();
  lcd.backlight();
  
  pinMode(BUTTON_PIN, INPUT_PULLUP); // Use internal resistor

  lcd.setCursor(0, 0);
  lcd.print("Temperature ");
  lcd.setCursor(0, 1);
  lcd.print("Display");
  delay(1500);
  lcd.clear();
  lcd.print("Initializing...");
  delay(2000);
  lcd.clear();
}

void loop() {
  // --- 1. Read Button State (Debounced Logic) ---
  bool currentButtonState = digitalRead(BUTTON_PIN);
  
  // Detect falling edge (Pressing the button pulls it to LOW)
  if (currentButtonState == LOW && lastButtonState == HIGH) {
    displayMode++;
    if (displayMode > 3) displayMode = 0;
    lcd.clear(); // Clear screen to prevent character "ghosting"
    delay(50);   // Simple debounce
  }
  lastButtonState = currentButtonState;

  // --- 2. Read Sensor & Calculate (Every 1 second) ---
  if (millis() - lastUpdate >= 1000) {
    readSensor();
    lastUpdate = millis();
  }

  // --- 3. Update Display based on Mode ---
  updateDisplay();
}

void readSensor() {
  Wire.beginTransmission(LM75_ADDR);
  Wire.write(0x00); 
  Wire.endTransmission();
  Wire.requestFrom(LM75_ADDR, 2);

  if (Wire.available() >= 2) {
    byte msb = Wire.read();
    byte lsb = Wire.read();
    int16_t rawData = (msb << 8) | lsb;
    currentTemp = (rawData >> 5) * 0.125;

    // Update Stats
    if (currentTemp < tempMin) tempMin = currentTemp;
    if (currentTemp > tempMax) tempMax = currentTemp;
    sampleCount++;
    tempSum += currentTemp;
    tempAvg = tempSum / sampleCount;
  }
}

void updateDisplay() {
  lcd.setCursor(0, 0);
  
  switch (displayMode) {
    case 0: // Live Temperature
      lcd.print("Mode: LIVE Temp   ");
      lcd.setCursor(0, 1);
      lcd.print("Temp: ");
      lcd.print(currentTemp, 2);
      lcd.print((char)223); // Degree symbol
      lcd.print("C  ");
      break;

    case 1: // Minimum
      lcd.print("Mode: MINIMUM   ");
      lcd.setCursor(0, 1);
      lcd.print("Min:  ");
      lcd.print(tempMin, 2);
      lcd.print((char)223);
      lcd.print("C  ");
      break;

    case 2: // Maximum
      lcd.print("Mode: MAXIMUM   ");
      lcd.setCursor(0, 1);
      lcd.print("Max:  ");
      lcd.print(tempMax, 2);
      lcd.print((char)223);
      lcd.print("C  ");
      break;

    case 3: // Average
      lcd.print("Mode: AVERAGE   ");
      lcd.setCursor(0, 1);
      lcd.print("Avg:  ");
      lcd.print(tempAvg, 2);
      lcd.print((char)223);
      lcd.print("C  ");
      break;
  }
}