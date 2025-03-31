#include "UartCli.h"

UartCli::UartCli(HardwareSerial &serial, CLICommand* commands, size_t commandCount){
  this->serial = &serial;
  this->bufferIndex = 0;
  memset(this->inputBuffer, 0, sizeof(this->inputBuffer));
  this->commands = commands;
  this->commandCount = commandCount;
}

void UartCli::begin(unsigned long baudRate) {
    this->serial->begin(baudRate);
    this->serial->println("UART Command Line Interface Initialized.");
    this->serial->println("Type 'h' for help.");
    this->serial->print("> "); // Prompt for the user
}

void UartCli::handle() {
    while (this->serial->available()) {
        char receivedChar = this->serial->read();

        // Echo character back to the terminal if it's printable
        if (receivedChar >= 32 && receivedChar <= 126) {
            this->serial->print(receivedChar);
            if (this->bufferIndex < UART_CLI_BUFFER_SIZE - 1) {
                this->inputBuffer[this->bufferIndex++] = receivedChar;
            }
        }
        // Handle backspace (ASCII 8) or delete (ASCII 127)
        else if ((receivedChar == '\b' || receivedChar == 127) && this->bufferIndex > 0) {
            this->bufferIndex--;
            // Move cursor back, overwrite with space, and move back again
            this->serial->print("\b \b");
        }
        // If the user presses Enter (newline or carriage return), process the command
        else if (receivedChar == '\n' || receivedChar == '\r') {
            // Move to a new line
            this->serial->println();

            // Null-terminate the string
            this->inputBuffer[this->bufferIndex] = '\0';

            // Only process the command if not empty
            if (this->bufferIndex > 0) {
                processCommand(this->inputBuffer);
            }

            // Reset buffer
            this->bufferIndex = 0;

            // Print a new prompt
            this->serial->print("> ");
        }
    }
}

void UartCli::processCommand(const char* input) {
    // If no commands are defined, just warn the user
    if (!this->commands || this->commandCount == 0) {
        this->serial->println("No commands available. Please set a command table.");
        return;
    }

    // Copy the input into a temporary buffer so we can modify it
    char buffer[UART_CLI_BUFFER_SIZE];
    strncpy(buffer, input, UART_CLI_BUFFER_SIZE - 1);
    buffer[UART_CLI_BUFFER_SIZE - 1] = '\0'; // Ensure null-termination

    // Find the first space to separate the command from the arguments
    char* spacePos = strchr(buffer, ' ');
    const char* args = ""; // Default to empty string if no arguments
    if (spacePos != nullptr) {
        // End the command string at the space
        *spacePos = '\0';
        // The text after the space is our "args"
        args = spacePos + 1;
    }

    // Now 'buffer' contains just the command, and 'args' contains anything after it
    for (size_t i = 0; i < this->commandCount; i++) {
        if (strcmp(this->commands[i].name, buffer) == 0) {
            // Found the command; call its function, passing 'args'
            this->commands[i].func(args);
            return;
        }
    }

    // If we get here, the command wasn't found
    this->serial->println("Unknown command. Type 'h' for help.");
}
