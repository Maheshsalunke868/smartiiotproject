#define BLYNK_PRINT Serial

#define BLYNK_TEMPLATE_ID "TMPL3IiLx6EBm"
#define BLYNK_TEMPLATE_NAME "smart parking"
#define BLYNK_AUTH_TOKEN "QfTBOJHhHQWMqyY1reAAx6blceumpAV1"

#include <WiFi.h>
#include <BlynkSimpleEsp32.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

char ssid[] = "Mahesh";
char pass[] = "7620679173";

LiquidCrystal_I2C lcd(0x27, 16, 2);
BlynkTimer timer;

const int sensor1 = 13;
const int sensor2 = 12;
const int sensor3 = 14;
const int sensor4 = 27;

void readSensors()
{
  int raw1 = digitalRead(sensor1);
  int raw2 = digitalRead(sensor2);
  int raw3 = digitalRead(sensor3);
  int raw4 = digitalRead(sensor4);

  // 1 = Empty, 0 = Full
  int isEmpty1 = (raw1 == HIGH) ? 1 : 0;
  int isEmpty2 = (raw2 == HIGH) ? 1 : 0;
  int isEmpty3 = (raw3 == HIGH) ? 1 : 0;
  int isEmpty4 = (raw4 == HIGH) ? 1 : 0;

  String st1 = (isEmpty1) ? "E" : "F";
  String st2 = (isEmpty2) ? "E" : "F";
  String st3 = (isEmpty3) ? "E" : "F";
  String st4 = (isEmpty4) ? "E" : "F";

  // Count empty and full slots
  int available = 0;
  if (isEmpty1 == 1) available++;
  if (isEmpty2 == 1) available++;
  if (isEmpty3 == 1) available++;
  if (isEmpty4 == 1) available++;

  int fullSlots = 4 - available;  // How many are full

  int prediction = (available > 0) ? 1 : 0;

  // ========================================
  // Build Available Slots Message
  // Example: "3 Slots Empty" or "2 Slots Empty"
  // ========================================
  String availableMsg = "";
  if (available == 0)
  {
    availableMsg = "0 Slots Empty";  // All full
  }
  else if (available == 1)
  {
    availableMsg = "1 Slot Empty";
  }
  else if (available == 2)
  {
    availableMsg = "2 Slots Empty";
  }
  else if (available == 3)
  {
    availableMsg = "3 Slots Empty";
  }
  else if (available == 4)
  {
    availableMsg = "4 Slots Empty";  // All empty
  }

  // ========================================
  // Build Full Slots Message
  // Example: "1 Slot Full" or "2 Slots Full"
  // ========================================
  String fullMsg = "";
  if (fullSlots == 0)
  {
    fullMsg = "0 Slots Full";
  }
  else if (fullSlots == 1)
  {
    fullMsg = "1 Slot Full";
  }
  else if (fullSlots == 2)
  {
    fullMsg = "2 Slots Full";
  }
  else if (fullSlots == 3)
  {
    fullMsg = "3 Slots Full";
  }
  else if (fullSlots == 4)
  {
    fullMsg = "4 Slots Full";  // All full
  }

  // ===== SERIAL DEBUG =====
  Serial.println("============================");
  Serial.print("S1:"); Serial.print(st1);
  Serial.print(" S2:"); Serial.print(st2);
  Serial.print(" S3:"); Serial.print(st3);
  Serial.print(" S4:"); Serial.println(st4);
  Serial.print("Available : "); Serial.println(availableMsg);
  Serial.print("Full      : "); Serial.println(fullMsg);
  Serial.print("Prediction: "); Serial.println(prediction);
  Serial.println("============================");

  // ===== LCD =====
  // Row 0: Slot status
  lcd.setCursor(0, 0);
  lcd.print("S1:"); lcd.print(st1);
  lcd.print(" S2:"); lcd.print(st2);
  lcd.print("    ");

  // Row 1: Available count
  lcd.setCursor(0, 1);
  lcd.print("S3:"); lcd.print(st3);
  lcd.print(" S4:"); lcd.print(st4);
  lcd.print("    ");

  // ===== BLYNK =====

  // V0-V3: Slot Status ("E" or "F")
  Blynk.virtualWrite(V0, st1);
  Blynk.virtualWrite(V1, st2);
  Blynk.virtualWrite(V2, st3);
  Blynk.virtualWrite(V3, st4);

  // V4-V7: Raw isEmpty (1 or 0)
  Blynk.virtualWrite(V4, isEmpty1);
  Blynk.virtualWrite(V5, isEmpty2);
  Blynk.virtualWrite(V6, isEmpty3);
  Blynk.virtualWrite(V7, isEmpty4);

  // V8: Prediction (0 or 1)
  Blynk.virtualWrite(V8, prediction);

  // V9: Available slots COUNT (Integer 0 to 4)
  // Force refresh
  Blynk.virtualWrite(V9, -1);
  Blynk.run();
  delay(100);
  Blynk.virtualWrite(V9, available);
  Blynk.run();

  // V10: Available Slots MESSAGE → "3 Slots Empty"
  Blynk.virtualWrite(V10, availableMsg);

  // V11: Full Slots MESSAGE → "1 Slot Full"
  Blynk.virtualWrite(V11, fullMsg);
}

void setup()
{
  Serial.begin(115200);

  pinMode(sensor1, INPUT);
  pinMode(sensor2, INPUT);
  pinMode(sensor3, INPUT);
  pinMode(sensor4, INPUT);

  lcd.init();
  lcd.backlight();
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Connecting WiFi");
  lcd.setCursor(0, 1);
  lcd.print("Please wait...");

  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("System Ready!");
  lcd.setCursor(0, 1);
  lcd.print("Smart Parking");
  delay(2000);
  lcd.clear();

  timer.setInterval(1000L, readSensors);
}

void loop()
{
  Blynk.run();
  timer.run();
}