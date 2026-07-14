#include <TinyGPSPlus.h>
#include <Wire.h>
#include <SPI.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_HTU21DF.h>
#include <Adafruit_BMP280.h>
#include <SD.h>

// PIN DEFINITIONS
#define SD_CS          5   
#define BMP_CS         10  
#define RFM96_CS       11  
#define GPS_ENABLE     6   
#define ROCK_ENABLE    9

// OBJECTS
TinyGPSPlus gps;
Adafruit_MPU6050 mpu;
Adafruit_HTU21DF htu = Adafruit_HTU21DF();
Adafruit_BMP280 bmp(BMP_CS); 

const char* filename = "FLIGHT.CSV";

void setup() {
  Serial.begin(115200);
  while (!Serial) delay(10); 

  Serial.println("Feather nRF52840 Flight Computer Initializing...");

  // 1. Initialize I2C Sensors
  if (!mpu.begin()) { 
    Serial.println("MPU6050 Error"); 
  }
  if (!htu.begin()) { 
    Serial.println("HTU21DF Error"); 
  }

  // 2. Power on UART devices
  pinMode(GPS_ENABLE, OUTPUT);
  digitalWrite(GPS_ENABLE, HIGH); 
  pinMode(ROCK_ENABLE, OUTPUT);
  digitalWrite(ROCK_ENABLE, HIGH); 

  // 3. Initialize GPS Hardware Serial
  Serial1.begin(9600); 

  // 4. Initialize BMP280 (SPI)
  if (!bmp.begin()) { Serial.println("BMP280 Error"); }

  // 5. Initialize SD Card and Create Header
  if (!SD.begin(SD_CS)) {
    Serial.println("SD Card Error!");
  } else {
    File dataFile = SD.open(filename, FILE_WRITE);
    if (dataFile) {
      dataFile.println("Temp(C),Pressure(hPa),Humidity(%),AccelX,Lat,Lng,Alt(m)");
      dataFile.close();
      Serial.println("SD Card Ready & Header Written.");
    }
  }
}

void loop() {
  // 1. FEED THE GPS
  while (Serial1.available() > 0) {
    gps.encode(Serial1.read());
  }

  // 2. READ ALL SENSORS
  float temp = bmp.readTemperature();
  float pressure = bmp.readPressure() / 100.0F;
  float humidity = htu.readHumidity();
  
  sensors_event_t a, g, temp_mpu;
  mpu.getEvent(&a, &g, &temp_mpu);

  // 3. LOG TO SD CARD
  File dataFile = SD.open(filename, FILE_WRITE);
  if (dataFile) {
    dataFile.print(temp);        dataFile.print(",");
    dataFile.print(pressure);    dataFile.print(",");
    dataFile.print(humidity);    dataFile.print(",");
    dataFile.print(a.acceleration.x); dataFile.print(",");
    
    if (gps.location.isValid()) {
      dataFile.print(gps.location.lat(), 6); dataFile.print(",");
      dataFile.print(gps.location.lng(), 6); dataFile.print(",");
      dataFile.println(gps.altitude.meters());
    } else {
      dataFile.println("0,0,0"); 
    }

    dataFile.close(); 
    Serial.println("Telemetry Logged.");
  }

  delay(2000); 
}