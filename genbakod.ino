#include <Wire.h>
#include <RTClib.h>
#include <OneWire.h>
#include <DallasTemperature.h>

// DS18B20 temperature sensors
#define ONE_WIRE_BUS_1 2  // Temperature sensor 1
#define ONE_WIRE_BUS_2 3  // Temperature sensor 2  
#define ONE_WIRE_BUS_3 4  // Temperature sensor 3

// RTC module
RTC_DS3231 rtc;
bool rtcAvailable = false;

// OneWire instances
OneWire oneWire1(ONE_WIRE_BUS_1);
OneWire oneWire2(ONE_WIRE_BUS_2);
OneWire oneWire3(ONE_WIRE_BUS_3);

// DallasTemperature instances
DallasTemperature sensor1(&oneWire1);
DallasTemperature sensor2(&oneWire2);
DallasTemperature sensor3(&oneWire3);

// Measurement interval (in milliseconds)
const unsigned long MEASUREMENT_INTERVAL = 300000; // 5 minutes (5 * 60 * 1000 = 300000 ms)
unsigned long lastMeasurement = 0;

// Array to store recent readings for bottom-to-top display
String readings[10]; // Store last 10 readings
int readingIndex = 0;
int totalReadings = 0;

void setup() {
  Serial.begin(9600);
  delay(1000); // Give time for serial to initialize
  
  Serial.println("Starting Temperature Monitoring System...");
  
  // Initialize RTC
  if (!rtc.begin()) {
    Serial.println("Couldn't find RTC - continuing without time...");
    rtcAvailable = false;
  } else {
    Serial.println("RTC found!");
    rtcAvailable = true;
    if (rtc.lostPower()) {
      Serial.println("RTC lost power, setting the time!");
      rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));
    }
  }
  
  // Initialize temperature sensors
  sensor1.begin();
  sensor2.begin();
  sensor3.begin();
  
  Serial.println("Temperature sensors initialized");
  Serial.println("Format: Time: HH.MM.SS Temperature 1: XX.XXc Temperature 2: XX.XXc Temperature 3: XX.XXc");
  Serial.println("----------------------------------------------------------------");
}

void loop() {
  unsigned long currentTime = millis();
  
  // Check if it's time for a new measurement
  if (currentTime - lastMeasurement >= MEASUREMENT_INTERVAL) {
    // Get current time from RTC
    String timeStr = "00.00.00"; // Default time
    if (rtcAvailable) {
      DateTime now = rtc.now();
      char timeBuffer[9];
      sprintf(timeBuffer, "%02d.%02d.%02d", now.hour(), now.minute(), now.second());
      timeStr = String(timeBuffer);
    }
    
    // Request temperature readings from all sensors
    sensor1.requestTemperatures();
    sensor2.requestTemperatures();
    sensor3.requestTemperatures();
    
    delay(100); // Small delay for sensor reading
    
    // Get temperature values
    float temp1 = sensor1.getTempCByIndex(0);
    float temp2 = sensor2.getTempCByIndex(0);
    float temp3 = sensor3.getTempCByIndex(0);
    
    // Check for valid readings
    if (temp1 == DEVICE_DISCONNECTED_C) temp1 = -999;
    if (temp2 == DEVICE_DISCONNECTED_C) temp2 = -999;
    if (temp3 == DEVICE_DISCONNECTED_C) temp3 = -999;
    
    // Create reading string
    String reading = "Time: " + timeStr + " Temperature 1: ";
    if (temp1 == -999) {
      reading += "ERROR";
    } else {
      reading += String(temp1, 2) + "c";
    }
    reading += " Temperature 2: ";
    if (temp2 == -999) {
      reading += "ERROR";
    } else {
      reading += String(temp2, 2) + "c";
    }
    reading += " Temperature 3: ";
    if (temp3 == -999) {
      reading += "ERROR";
    } else {
      reading += String(temp3, 2) + "c";
    }
    
    // Store reading in array
    readings[readingIndex] = reading;
    readingIndex = (readingIndex + 1) % 10;
    if (totalReadings < 10) totalReadings++;
    
    // Clear screen (simple approach)
    for (int i = 0; i < 50; i++) {
      Serial.println();
    }
    
    // Display header
    Serial.println("Temperature Monitoring System - Bottom to Top Display");
    Serial.println("Format: Time: HH.MM.SS Temperature 1: XX.XXc Temperature 2: XX.XXc Temperature 3: XX.XXc");
    Serial.println("----------------------------------------------------------------");
    
    // Display readings in bottom-to-top order
    for (int i = 0; i < totalReadings; i++) {
      int displayIndex = (readingIndex - 1 - i + 10) % 10;
      if (readings[displayIndex].length() > 0) {
        Serial.println(readings[displayIndex]);
      }
    }
    
    lastMeasurement = currentTime;
  }
} 