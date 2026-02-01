#include <Wire.h>
#include <Adafruit_ADS1X15.h>
#include <OneWire.h>
#include <DallasTemperature.h>

// ADS1115
Adafruit_ADS1115 adsElectrodes; 
Adafruit_ADS1115 adsSensors;    

// DS18B20
#define ONE_WIRE_BUS 2
OneWire oneWire(ONE_WIRE_BUS);
DallasTemperature tempSensor(&oneWire);

void setup() {
  Serial.begin(115200);
  delay(200);

  adsElectrodes.begin(0x48);
  adsElectrodes.setGain(GAIN_SIXTEEN);

  adsSensors.begin(0x49);
  adsSensors.setGain(GAIN_ONE);

  tempSensor.begin();
}

void loop() {




  tempSensor.requestTemperatures();
  float tempC = tempSensor.getTempCByIndex(0);

  // Sensors
  const float LSB_sens_mV = 0.125f;
  float ph_V   = adsSensors.readADC_SingleEnded(0) * LSB_sens_mV / 1000.0;
  float tds_V  = adsSensors.readADC_SingleEnded(1) * LSB_sens_mV / 1000.0;
  float uv_V   = adsSensors.readADC_SingleEnded(2) * LSB_sens_mV / 1000.0;
  float soil_V = adsSensors.readADC_SingleEnded(3) * LSB_sens_mV / 1000.0;

  Serial.print("{");
  Serial.print("\"Temp\":"); Serial.print(tempC, 2); Serial.print(",");
  Serial.print("\"Soil\":"); Serial.print(soil_V, 3);
  Serial.println("}");

  delay(10000);
}
