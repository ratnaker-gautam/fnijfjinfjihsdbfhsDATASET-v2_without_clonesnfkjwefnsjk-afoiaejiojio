//Falcon-180B DATASET v1.0 Category: Smart home automation ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TRUE 1
#define FALSE 0
#define MAX_COMMAND_LENGTH 50

// struct to hold command and its corresponding function pointer
typedef struct {
    char* command;
    void (*function)(void);
} Command;

// function prototypes
void turnOnLight(void);
void turnOffLight(void);
void setTemperature(int temperature);
void playMusic(char* song);
void stopMusic(void);

// array of commands and their corresponding function pointers
Command commands[] = {
    {"turn on light", turnOnLight},
    {"turn off light", turnOffLight},
    {"set temperature", setTemperature},
    {"play music", playMusic},
    {"stop music", stopMusic}
};

int main() {
    char input[MAX_COMMAND_LENGTH];
    int i, numCommands = sizeof(commands)/sizeof(Command);

    printf("Welcome to the Smart Home Automation System!\n");
    printf("Enter a command:\n");

    while(1) {
        fgets(input, MAX_COMMAND_LENGTH, stdin);
        input[strcspn(input, "\n")] = '\0'; // remove newline character

        for(i=0; i<numCommands; i++) {
            if(strcmp(input, commands[i].command) == 0) {
                commands[i].function();
                break;
            }
        }

        if(i == numCommands) {
            printf("Invalid command. Please try again.\n");
        }
    }

    return 0;
}

// function to turn on the light
void turnOnLight(void) {
    printf("Turning on the light...\n");
}

// function to turn off the light
void turnOffLight(void) {
    printf("Turning off the light...\n");
}

// function to set the temperature
void setTemperature(int temperature) {
    printf("Setting temperature to %d degrees...\n", temperature);
}

// function to play music
void playMusic(char* song) {
    printf("Playing %s...\n", song);
}

// function to stop music
void stopMusic(void) {
    printf("Stopping music...\n");
}