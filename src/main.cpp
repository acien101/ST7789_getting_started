// faust sawtooth example for PICO_DSP development board with 4MB Flash & PSRAM Enabled
// DSP task and i2s driver running on core 1

#include <Arduino.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "eq.h"
#include "WM8978.h"

#if !(USING_DEFAULT_ARDUINO_LOOP_STACK_SIZE)
  uint16_t USER_CONFIG_ARDUINO_LOOP_STACK_SIZE = 8192;
#endif

#define PIN_1 4
#define PIN_2 33
#define PIN_3 12
#define PIN_4 15

WM8978 wm8978;
float freq = 0; 
float gain = 0;

eq* DSP = new eq(48000, 32);

void setup() {

  Serial.begin(115200);

  pinMode(21, INPUT);
  
  // Init audio codec
  WM8978 wm8978;
  wm8978.init();
  wm8978.addaCfg(1,1);
  wm8978.inputCfg(0,1,0);
  wm8978.outputCfg(1,0);
  wm8978.sampleRate(0); 
  wm8978.micGain(30);
  wm8978.auxGain(0);
  wm8978.lineinGain(30);
  wm8978.spkVolSet(50);
  wm8978.hpVolSet(30,30);
  wm8978.i2sCfg(2,0);  //format 12S, length 16bit

  wm8978.i2sCfg(2,0);
  

  DSP->start();

  vTaskDelay(pdMS_TO_TICKS(100));
  

} 

float mapFloat(float x, float in_min, float in_max, float out_min, float out_max) {
    return (x - in_min) * (out_max - out_min) / (in_max - in_min) + out_min;
}

void loop() {
  vTaskDelay(pdMS_TO_TICKS(10));

  
  float value1 = mapFloat(analogRead(PIN_1), 0, 4400, -70, 10);
  float value2 = mapFloat(analogRead(PIN_2), 0, 4400, -70, 10);
  float value3 = mapFloat(analogRead(PIN_3), 0, 4400, -70, 10);
  float value4 = mapFloat(analogRead(PIN_4), 0, 4400, -70, 10);

  DSP->setParamValue("Band 1", value1); 
  DSP->setParamValue("Band 2", value2); 
  DSP->setParamValue("Band 3", value3); 
  DSP->setParamValue("Band 4", value4);


  
  
  Serial.print("Pin 2: ");
  Serial.print(DSP->getParamValue("Band 1"));
  Serial.print("\tPin 33: ");
  Serial.print(DSP->getParamValue("Band 2"));
  Serial.print("\tPin 12: ");
  Serial.print(DSP->getParamValue("Band 3"));
  Serial.print("\tPin 15: ");
  Serial.println(DSP->getParamValue("Band 4"));


  vTaskDelay(pdMS_TO_TICKS(100));
    
}