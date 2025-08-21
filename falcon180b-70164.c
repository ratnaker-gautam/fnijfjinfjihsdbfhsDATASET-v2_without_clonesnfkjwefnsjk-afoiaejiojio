//Falcon-180B DATASET v1.0 Category: Smart home light control ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LIGHTS 10
#define MAX_COMMANDS 10

typedef struct {
    char name[20];
    int status;
} Light;

typedef struct {
    char command[20];
    int (*function)(int, int, int);
} Command;

Light lights[MAX_LIGHTS];
Command commands[MAX_COMMANDS];

int turnOn(int lightId, int brightness) {
    printf("Turning on light %d with brightness %d\n", lightId, brightness);
    return 0;
}

int turnOff(int lightId) {
    printf("Turning off light %d\n", lightId);
    return 0;
}

int setBrightness(int lightId, int brightness) {
    printf("Setting brightness of light %d to %d\n", lightId, brightness);
    return 0;
}

void addLight(char* name) {
    int i = 0;
    while (i < MAX_LIGHTS && lights[i].status == 1) {
        i++;
    }
    if (i == MAX_LIGHTS) {
        printf("Maximum number of lights reached\n");
        return;
    }
    strcpy(lights[i].name, name);
    lights[i].status = 1;
}

void addCommand(char* command, int (*function)(int, int, int)) {
    int i = 0;
    while (i < MAX_COMMANDS && commands[i].function!= NULL) {
        i++;
    }
    if (i == MAX_COMMANDS) {
        printf("Maximum number of commands reached\n");
        return;
    }
    strcpy(commands[i].command, command);
    commands[i].function = function;
}

int executeCommand(char* command) {
    int i = 0;
    while (i < MAX_COMMANDS && strcmp(commands[i].command, command)!= 0) {
        i++;
    }
    if (i == MAX_COMMANDS) {
        printf("Invalid command\n");
        return -1;
    }
    return commands[i].function(atoi(command+strlen(commands[i].command)+1), atoi(command+strlen(commands[i].command)+2), atoi(command+strlen(commands[i].command)+3));
}

int main() {
    addLight("Living Room");
    addLight("Bedroom");
    addLight("Kitchen");
    addCommand("turn on", turnOn);
    addCommand("turn off", turnOff);
    addCommand("set brightness", setBrightness);
    while(1) {
        char command[100];
        printf("Enter command: ");
        scanf("%s", command);
        executeCommand(command);
    }
    return 0;
}