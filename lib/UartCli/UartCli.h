#ifndef UARTCLI_H
#define UARTCLI_H

#include <Arduino.h>

// The maximum size of the command buffer
#define UART_CLI_BUFFER_SIZE 64

typedef void (*CommandFunc)(const char* args);

typedef struct{
    const char* name;
    CommandFunc func;     // Function pointer to the command function
    const char* help;   // Optional help text
} CLICommand;

class UartCli {
  // The serial interface used by this CLI
  HardwareSerial* serial;

  // Internal buffer for incoming user input
  char inputBuffer[UART_CLI_BUFFER_SIZE];
  size_t bufferIndex;

  CLICommand* commands;
  size_t commandCount;

  public:
    UartCli(HardwareSerial &serial, CLICommand* commands, size_t commandCount);

    void begin(unsigned long baudRate = 115200);

    void handle();
  private:
    void processCommand(const char* command);
};

#endif
