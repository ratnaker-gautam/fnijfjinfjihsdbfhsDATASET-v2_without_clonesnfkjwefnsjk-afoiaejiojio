//Falcon-180B DATASET v1.0 Category: Smart home light control ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_LIGHTS 10
#define MAX_COMMANDS 50
#define LIGHT_ON 1
#define LIGHT_OFF 0

typedef struct {
    char name[50];
    int status;
} Light;

typedef struct {
    char command[50];
    bool isLight;
    int lightIndex;
} Command;

Light lights[MAX_LIGHTS];
Command commands[MAX_COMMANDS];
int numLights = 0;
int numCommands = 0;

void addLight(char* name) {
    strcpy(lights[numLights].name, name);
    lights[numLights].status = LIGHT_OFF;
    numLights++;
}

void addCommand(char* command) {
    strcpy(commands[numCommands].command, command);
    commands[numCommands].isLight = false;
    numCommands++;
}

void parseCommands() {
    for (int i = 0; i < numCommands; i++) {
        if (commands[i].isLight) {
            int index = -1;
            for (int j = 0; j < numLights; j++) {
                if (strcmp(commands[i].command, lights[j].name) == 0) {
                    index = j;
                    break;
                }
            }
            if (index!= -1) {
                commands[i].lightIndex = index;
            } else {
                printf("Invalid light name: %s\n", commands[i].command);
            }
        } else {
            printf("Invalid command: %s\n", commands[i].command);
        }
    }
}

void executeCommands() {
    for (int i = 0; i < numCommands; i++) {
        if (commands[i].isLight) {
            if (commands[i].command[0] == 't') {
                lights[commands[i].lightIndex].status = LIGHT_ON;
            } else if (commands[i].command[0] == 'f') {
                lights[commands[i].lightIndex].status = LIGHT_OFF;
            }
        }
    }
}

int main() {
    addLight("Living Room");
    addLight("Bedroom");
    addLight("Kitchen");

    addCommand("turn on living room light");
    addCommand("turn off bedroom light");
    addCommand("toggle kitchen light");

    parseCommands();
    executeCommands();

    for (int i = 0; i < numLights; i++) {
        if (lights[i].status == LIGHT_ON) {
            printf("Light %s is on\n", lights[i].name);
        } else {
            printf("Light %s is off\n", lights[i].name);
        }
    }

    return 0;
}