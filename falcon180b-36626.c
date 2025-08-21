//Falcon-180B DATASET v1.0 Category: Smart home automation ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COMMANDS 10
#define MAX_COMMAND_LENGTH 50

typedef struct {
    char *command;
    void (*function)(void);
} Command;

void turnOnLight(void) {
    printf("Turning on the light.\n");
}

void turnOffLight(void) {
    printf("Turning off the light.\n");
}

void setTemperature(int temperature) {
    printf("Setting temperature to %d degrees Celsius.\n", temperature);
}

int main(void) {
    Command commands[MAX_COMMANDS];
    int numCommands = 0;

    commands[numCommands++] = (Command) { "turnOnLight", turnOnLight };
    commands[numCommands++] = (Command) { "turnOffLight", turnOffLight };
    commands[numCommands++] = (Command) { "setTemperature", setTemperature };

    char input[MAX_COMMAND_LENGTH];
    while (1) {
        printf("Enter a command: ");
        fgets(input, MAX_COMMAND_LENGTH, stdin);

        int i;
        for (i = 0; i < numCommands; i++) {
            if (strcmp(input, commands[i].command) == 0) {
                commands[i].function();
                break;
            }
        }

        if (i == numCommands) {
            printf("Invalid command.\n");
        }
    }

    return 0;
}