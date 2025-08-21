//Falcon-180B DATASET v1.0 Category: Smart home automation ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_COMMANDS 20
#define MAX_COMMAND_LENGTH 50

typedef struct {
    char *command;
    void (*function)();
} Command;

void turnOnLight() {
    printf("Turning on the lights\n");
}

void turnOffLight() {
    printf("Turning off the lights\n");
}

void playMusic() {
    printf("Playing music\n");
}

void stopMusic() {
    printf("Stopping music\n");
}

int main() {
    char input[MAX_COMMAND_LENGTH];
    Command commands[MAX_COMMANDS];
    int numCommands = 0;

    // Add commands
    commands[numCommands].command = "turn on light";
    commands[numCommands].function = turnOnLight;
    numCommands++;

    commands[numCommands].command = "turn off light";
    commands[numCommands].function = turnOffLight;
    numCommands++;

    commands[numCommands].command = "play music";
    commands[numCommands].function = playMusic;
    numCommands++;

    commands[numCommands].command = "stop music";
    commands[numCommands].function = stopMusic;
    numCommands++;

    while(1) {
        printf("Enter a command: ");
        fgets(input, MAX_COMMAND_LENGTH, stdin);
        input[strcspn(input, "\n")] = '\0'; // Remove newline character

        // Check if command matches any of the commands
        for(int i = 0; i < numCommands; i++) {
            if(strcmp(input, commands[i].command) == 0) {
                commands[i].function();
                break;
            }
        }
    }

    return 0;
}