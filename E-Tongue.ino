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
  // ----- electrodes -----
  const float LSB_elect_mV = 0.0078125f;
  float ss_mV = adsElectrodes.readADC_SingleEnded(1) * LSB_elect_mV;
  float cu_mV = adsElectrodes.readADC_SingleEnded(2) * LSB_elect_mV;
  float zn_mV = adsElectrodes.readADC_SingleEnded(3) * LSB_elect_mV;

  // Ag/Pt via Arduino analog
  const float LSB_arduino_mV = 5000.0 / 1023.0;
  float ag_mV = analogRead(A0) * LSB_arduino_mV;
  float pt_mV = analogRead(A1) * LSB_arduino_mV;


  tempSensor.requestTemperatures();
  float tempC = tempSensor.getTempCByIndex(0);

  // Sensors
  const float LSB_sens_mV = 0.125f;
  float ph_V   = adsSensors.readADC_SingleEnded(0) * LSB_sens_mV / 1000.0;
  float tds_V  = adsSensors.readADC_SingleEnded(1) * LSB_sens_mV / 1000.0;
  float uv_V   = adsSensors.readADC_SingleEnded(2) * LSB_sens_mV / 1000.0;
  float soil_V = adsSensors.readADC_SingleEnded(3) * LSB_sens_mV / 1000.0;

  Serial.print("{");
  Serial.print("\"SS\":");   Serial.print(ss_mV, 3); Serial.print(",");
  Serial.print("\"Cu\":");   Serial.print(cu_mV, 3); Serial.print(",");
  Serial.print("\"Zn\":");   Serial.print(zn_mV, 3); Serial.print(",");
  Serial.print("\"Ag\":");   Serial.print(ag_mV, 2); Serial.print(",");
  Serial.print("\"Pt\":");   Serial.print(pt_mV, 2); Serial.print(",");
  Serial.print("\"Temp\":"); Serial.print(tempC, 2); Serial.print(",");
  Serial.print("\"pH\":");   Serial.print(ph_V, 3); Serial.print(",");
  Serial.print("\"TDS\":");  Serial.print(tds_V, 3); Serial.print(",");
  Serial.print("\"UV\":");   Serial.print(uv_V, 3); Serial.print(","); 
  Serial.print("\"Soil\":"); Serial.print(soil_V, 3);
  Serial.println("}");

  delay(10000);
}
