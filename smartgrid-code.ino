#include <SoftwareSerial.h>

// Define Pins
SoftwareSerial mySerial(2, 3); [cite_start]// RX, TX for ESP8266 communication [cite: 1402]
[cite_start]#define Buzzer 12              // Pin for Buzzer or Relay Trip [cite: 1405]

// Variables for calculations
int max_v = 0;
double Veff = 0; 
double Voltage = 0; 
double Current = 0; 
double Watts = 0;
int sensitivity = 185; [cite_start]// Sensitivity for ACS712 5A module [cite: 1408]
int offsetvoltage = 2500; // Zero point for 5V ACS712 (usually 2500mV)

void setup() {
  Serial.begin(9600);    // Serial Monitor
  mySerial.begin(9600);  // ESP8266 Serial
  
  pinMode(LED_BUILTIN, OUTPUT);
  pinMode(Buzzer, OUTPUT);

  // Initialize ESP8266
  mySerial.println("ATE0"); delay(500);
  mySerial.println("AT+CIPMUX=1"); delay(500);
  mySerial.println("AT+CIPSERVER=1,80"); delay(500); [cite_start]// Start Web Server on Port 80 [cite: 1416]

  // Startup LED Blink sequence
  for (int i = 0; i < 5; i++) {
    digitalWrite(LED_BUILTIN, HIGH); delay(400);
    digitalWrite(LED_BUILTIN, LOW); delay(100);
  }
}

void loop() {
  max_v = 0;

  // Read Voltage Sensor (ZMPT101B) peak value
  for (int i = 0; i < 100; i++) {
    max_v = max(max_v, analogRead(A0)); [cite_start]// Read from A0 [cite: 1427]
    delay(1);
  }

  // Calculate Effective Voltage (Calibration formula from project)
  if (max_v != 0) {
    Veff = (((max_v / sqrt(2)) - 420.76) / -90.24) * -210.2 + 210.2; [cite_start]// [cite: 1429]
  } else {
    Veff = 0;
  }

  // Read Current Sensor (ACS712)
  double rawVoltage = (analogRead(A1) * 5000.0) / 1024.0; [cite_start]// Read from A1 [cite: 1430]
  Current = ((rawVoltage - offsetvoltage) / sensitivity) / sqrt(2); [cite_start]// [cite: 1431]
  
  // Calculate Power
  Watts = Veff * Current; [cite_start]// [cite: 1432]

  // Print to Serial Monitor
  Serial.print("Voltage: "); Serial.print(Veff);
  Serial.print("V, Current: "); Serial.print(Current);
  Serial.print("A, Power: "); Serial.println(Watts);

  // Send Data to Webpage (ESP8266)
  mySerial.println("AT+CIPSEND=0,100"); [cite_start]// Prepare to send data [cite: 1435]
  delay(100);
  mySerial.print("Voltage: "); mySerial.print(Veff); mySerial.print("V");
  mySerial.print(" Current: "); mySerial.print(Current); mySerial.print("A");
  mySerial.print(" Power: "); mySerial.print(Watts); mySerial.print("W");
  
  [cite_start]// Fault Detection Logic [cite: 1437]
  // Undervoltage (<200V), Overvoltage (>230V), or Overload (>100W)
  if (Veff > 230 || Veff < 100 || Watts >= 100) { 
    digitalWrite(Buzzer, HIGH); [cite_start]// Trip Relay/Buzzer [cite: 1439]
    delay(1000);
    digitalWrite(Buzzer, LOW);
  }
  
  delay(1000);
}