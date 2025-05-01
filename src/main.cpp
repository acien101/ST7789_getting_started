// faust sawtooth example for PICO_DSP development board with 4MB Flash & PSRAM Enabled
// DSP task and i2s driver running on core 1

#include <Arduino.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "SinGen.h"
#include "UartCli.h"
#include "AudioControlSGTL5000.h"
#include <Wire.h>

#if !(USING_DEFAULT_ARDUINO_LOOP_STACK_SIZE)
  uint16_t USER_CONFIG_ARDUINO_LOOP_STACK_SIZE = 8192;
#endif

AudioControlSGTL5000 audio;

SinGen* DSP = new SinGen(42000, 32);


// 1) Define your command functions
void helpCommand(const char* args) {
    Serial.println("Available commands:");
    // This example manually lists commands for demonstration
    // For a large table, you could iterate over it if you store it globally
    Serial.println("  h      : Display help");
    Serial.println("  func1  : Example function 1");
    Serial.println("  func2  : Example function 2");
    Serial.println("  ls  : List files in SD");
    Serial.println("  cat  : Print a file. Usage: cat <filename>");
    Serial.println("  rgb  : Print RGB a file. Usage: rgb <filename>");
    Serial.println("  gif  : Print GIF a file. Usage: gif <filename>");
    Serial.println("  freq  : Modify frequency. Usage: freq <Hz>");
    Serial.println("  gain  : Modify gain. Usage: freq <Gain>");
}

void func1Command(const char* args) {
    Serial.println(args);
}

void func2Command(const char* args) {
    Serial.println("Function 2 executed!");
}

void setFreq(const char* args){
  int freq = atoi(args);
  if(freq < 20 || freq > 20000){
    Serial.println("Frequency out of range");
    return;
  }
  DSP->setParamValue("freq", freq);
}

void setGain(const char* args){
  float gain = atof(args);
  if(gain < 0 || gain > 2){
    Serial.println("Gain out of range");
    return;
  }
  DSP->setParamValue("gain", gain);
}


CLICommand commandTable[] = {
    {"h",     helpCommand,  "Display help information"},
    {"freq",  setFreq, "Change frequency"},
    {"gain",  setGain, "Change gain"}
};

UartCli cli = UartCli(Serial, commandTable, sizeof(commandTable)/sizeof(commandTable[0]));

TaskHandle_t updateCliTaskHandle = NULL;    // Task handler for the buzer function

void xTaskUpdateCli(void *param){
  while(true){
    cli.handle();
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

  cli.begin();

  DSP->start();
  DSP->setParamValue("freq", 200); 
  DSP->setParamValue("gain", 0.1); 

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