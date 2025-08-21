//Falcon-180B DATASET v1.0 Category: Smart home light control ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LIGHTS 10
#define MAX_COMMANDS 50
#define MAX_COMMAND_LENGTH 20

// Struct to hold light information
typedef struct {
    char name[MAX_COMMAND_LENGTH];
    int status;
} Light;

// Struct to hold command information
typedef struct {
    char command[MAX_COMMAND_LENGTH];
    int lightIndex;
} Command;

// Function to parse commands and update light status
void parseCommands(Light lights[], Command commands[], int numCommands) {
    for (int i = 0; i < numCommands; i++) {
        int lightIndex = -1;
        for (int j = 0; j < MAX_LIGHTS; j++) {
            if (strcmp(commands[i].command, lights[j].name) == 0) {
                lightIndex = j;
                break;
            }
        }
        if (lightIndex!= -1) {
            if (strcmp(commands[i].command, "on") == 0) {
                lights[lightIndex].status = 1;
            } else if (strcmp(commands[i].command, "off") == 0) {
                lights[lightIndex].status = 0;
            }
        }
    }
}

// Function to print light status
void printLightStatus(Light lights[], int numLights) {
    for (int i = 0; i < numLights; i++) {
        if (lights[i].status == 1) {
            printf("%s is on\n", lights[i].name);
        } else {
            printf("%s is off\n", lights[i].name);
        }
    }
}

int main() {
    // Initialize lights
    Light lights[MAX_LIGHTS];
    for (int i = 0; i < MAX_LIGHTS; i++) {
        strcpy(lights[i].name, "Light");
        sprintf(lights[i].name + 5, "%d", i + 1);
        lights[i].status = 0;
    }

    // Initialize commands
    Command commands[MAX_COMMANDS];
    int numCommands = 0;

    // Parse user input for commands
    char input[MAX_COMMAND_LENGTH];
    while (fgets(input, MAX_COMMAND_LENGTH, stdin)!= NULL) {
        strtok(input, " ");
        strcpy(commands[numCommands].command, input);
        numCommands++;
    }

    // Parse commands and update light status
    parseCommands(lights, commands, numCommands);

    // Print light status
    printLightStatus(lights, MAX_LIGHTS);

    return 0;
}