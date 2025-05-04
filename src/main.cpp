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

AudioControlSGTL5000 audio;

SpringEcho* DSP = new SpringEcho(42000, 32);


// 1) Define your command functions
void helpCommand(const char* args) {


  Serial.println("Available commands:");
  // This example manually lists commands for demonstration
  // For a large table, you could iterate over it if you store it globally
  Serial.println("  h      : Display help");
  Serial.println("  set      : Set a parameter value");
}

void setParamCommand(const char* args) {
// Copy the input string so we can safely modify it
char buffer[64];
strncpy(buffer, args, sizeof(buffer));
buffer[sizeof(buffer) - 1] = '\0';  // Ensure null termination

// Find the first space to split name and value
char* paramName = strtok(buffer, " ");
char* paramValueStr = strtok(NULL, " ");

if (!paramName || !paramValueStr) {
    Serial.println("Usage: set <param> <value>");
    return;
}

// Convert value to float
float value = atof(paramValueStr);

// Apply the parameter
DSP->setParamValue(paramName, value);

Serial.printf("Set param '%s' to value %.3f\r\n", paramName, value);
}

CLICommand commandTable[] = {
  {"h",     helpCommand},
  {"set",  setParamCommand}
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