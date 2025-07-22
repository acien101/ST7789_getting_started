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

#define PIN_FEEDBACK_GAIN 12
#define PIN_DELAY 11
#define PIN_PITCH_SHIFT 10
#define PIN_WET_AMOUNT 13

#define NUM_SAMPLES 32  // Size of moving average buffer

float feedback_gain = 0.5;
float delay_s = 0.5;
float pitch_shift = 0;
float wet_amount = 0.5;

AudioControlSGTL5000 audio;

SpringEcho* DSP = new SpringEcho(42000, 32);

// === Averaging Buffers ===
uint16_t fbGainBuf[NUM_SAMPLES] = {};
uint16_t delayBuf[NUM_SAMPLES] = {};
uint16_t pitchBuf[NUM_SAMPLES] = {};
uint16_t wetBuf[NUM_SAMPLES] = {};

uint8_t bufIndex = 0;

float mapFloat(float x, float in_min, float in_max, float out_min, float out_max) {
  return (x - in_min) * (out_max - out_min) / (in_max - in_min) + out_min;
}

float readAverage(uint16_t* buf, int pin) {
  buf[bufIndex] = analogRead(pin);
  uint32_t sum = 0;
  for (int i = 0; i < NUM_SAMPLES; ++i) {
    sum += buf[i];
  }
  return sum / (float)NUM_SAMPLES;
}

void getValues(){
  bufIndex = (bufIndex + 1) % NUM_SAMPLES;

  float raw_feedback = readAverage(fbGainBuf, PIN_FEEDBACK_GAIN);
  float raw_delay = readAverage(delayBuf, PIN_DELAY);
  float raw_pitch = readAverage(pitchBuf, PIN_PITCH_SHIFT);
  float raw_wet = readAverage(wetBuf, PIN_WET_AMOUNT);

  feedback_gain = mapFloat(raw_feedback, 0, 4095, 0, 1);
  delay_s       = mapFloat(raw_delay, 0, 4095, 0, 1);
  pitch_shift   = mapFloat(raw_pitch, 0, 4095, -6, 6);
  wet_amount    = mapFloat(raw_wet, 0, 4095, 0, 1);
}

void printValues() {
  Serial.printf("\rFeedbackGain: %.2f  Delay_s: %.2f  PitchShift: %.2f  WetAmount: %.2f  ", 
                feedback_gain, delay_s, pitch_shift, wet_amount);
  Serial.flush();  // Ensure data is sent immediately
}

void dspSetParams(){
  DSP->setParamValue("FeedbackGain", round(feedback_gain * 10.0f) / 10.0f);
  DSP->setParamValue("Delay_s",      round(delay_s * 10.0f) / 10.0f);
  DSP->setParamValue("PitchShift",   round(pitch_shift * 10.0f) / 10.0f);
  DSP->setParamValue("WetAmount",    round(wet_amount * 10.0f) / 10.0f);
}

TaskHandle_t updateCliTaskHandle = NULL;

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

  Serial.print("CPU Frequency: ");
  Serial.print(getCpuFrequencyMhz());
  Serial.println(" MHz");

  if(!audio.enable()){
    Serial.println("Something wrong happened");
  }
  audio.volume(0.8);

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
