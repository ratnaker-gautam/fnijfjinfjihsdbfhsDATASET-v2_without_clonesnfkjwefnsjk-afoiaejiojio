//Falcon-180B DATASET v1.0 Category: Smart home automation ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_COMMANDS 10
#define MAX_COMMAND_LENGTH 20
#define MAX_RESPONSE_LENGTH 100

typedef struct {
    char *command;
    void (*handler)(char *params);
} Command;

void turnOnLight(char *params) {
    printf("Turning on the light.\n");
}

void turnOffLight(char *params) {
    printf("Turning off the light.\n");
}

void setTemperature(char *params) {
    printf("Setting the temperature to %s.\n", params);
}

int main() {
    Command commands[MAX_COMMANDS];
    int numCommands = 0;

    commands[numCommands++] = (Command) {"turnOnLight", turnOnLight};
    commands[numCommands++] = (Command) {"turnOffLight", turnOffLight};
    commands[numCommands++] = (Command) {"setTemperature", setTemperature};

    char input[MAX_COMMAND_LENGTH];
    while (fgets(input, MAX_COMMAND_LENGTH, stdin)!= NULL) {
        char *command = strtok(input, " ");
        if (command == NULL) {
            continue;
        }

        for (int i = 0; i < numCommands; i++) {
            if (strcmp(command, commands[i].command) == 0) {
                char *params = strtok(NULL, " ");
                commands[i].handler(params);
                break;
            }
        }
    }

    return 0;
}