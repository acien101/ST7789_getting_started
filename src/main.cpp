// faust sawtooth example for PICO_DSP development board with 4MB Flash & PSRAM Enabled
// DSP task and i2s driver running on core 1

#include <Arduino.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "SpringEcho.h"
#include "UartCli.h"
#include "AudioControlSGTL5000.h"
#include <Wire.h>

#if !(USING_DEFAULT_ARDUINO_LOOP_STACK_SIZE)
  uint16_t USER_CONFIG_ARDUINO_LOOP_STACK_SIZE = 8192;
#endif

#define PIN_FEEDBACK_GAIN 10
#define PIN_DELAY 11
#define PIN_PITCH_SHIFT 12
#define PIN_WET_AMOUNT 9

float feedback_gain = 0.5;
float delay_s = 0.5;
float pitch_shift = 0;
float wet_amount = 0.5;

AudioControlSGTL5000 audio;

SpringEcho* DSP = new SpringEcho(42000, 32);

float mapFloat(float x, float in_min, float in_max, float out_min, float out_max) {
  return (x - in_min) * (out_max - out_min) / (in_max - in_min) + out_min;
}

void getValues(){
  feedback_gain = mapFloat(analogRead(PIN_FEEDBACK_GAIN), 0, 4095, 0, 1);
  delay_s = mapFloat(analogRead(PIN_DELAY), 0, 4095, 0, 1);
  pitch_shift = mapFloat(analogRead(PIN_PITCH_SHIFT), 0, 4095, -12, 12);
  wet_amount = mapFloat(analogRead(PIN_WET_AMOUNT), 0, 4095, 0, 1);
}

void printValues() {
  Serial.printf("\rFeedbackGain: %.2f  Delay_s: %.2f  PitchShift: %.2f  WetAmount: %.2f  ", 
                feedback_gain, delay_s, pitch_shift, wet_amount);

  Serial.flush();  // Ensure data is sent immediately
}

void dspSetParams(){
  DSP->setParamValue("FeedbackGain", feedback_gain);
  DSP->setParamValue("Delay_s", delay_s);
  DSP->setParamValue("PitchShift", pitch_shift);
  DSP->setParamValue("WetAmount", wet_amount);
}


TaskHandle_t updateCliTaskHandle = NULL;    // Task handler for the buzer function

void xTaskUpdateCli(void *param){
  while(true){
    getValues();
    dspSetParams();
    //printValues();

    vTaskDelay(pdMS_TO_TICKS(10));
  }
}

void setup() {

  Serial.begin(115200);
  
  if(psramFound()) {
    Serial.println("PSRAM is enabled and working!");
    Serial.print("Free PSRAM: ");
    Serial.println(ESP.getFreePsram());
  } else {
    Serial.println("PSRAM not found.");
  }

  // Print CPU frequency
  Serial.print("CPU Frequency: ");
  Serial.print(getCpuFrequencyMhz());
  Serial.println(" MHz");

  if(!audio.enable()){
    Serial.println("Something wrong happened");
  }
  audio.volume(0.5);

  DSP->start();
  
  DSP->setParamValue("FeedbackGain", 0.5); 
  DSP->setParamValue("Delay_s", 0.5); 
  DSP->setParamValue("PitchShift", 0); 
  DSP->setParamValue("WetAmount", 0.5); 

  xTaskCreatePinnedToCore(
    xTaskUpdateCli,
    "Cli task",
    4096,
    NULL,
    1,
    &updateCliTaskHandle,
    1
  );

  vTaskDelay(pdMS_TO_TICKS(100));
  

} 

void loop() {

  vTaskDelay(pdMS_TO_TICKS(10));
    
}