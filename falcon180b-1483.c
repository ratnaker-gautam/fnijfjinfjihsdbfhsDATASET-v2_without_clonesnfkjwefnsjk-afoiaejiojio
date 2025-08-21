//Falcon-180B DATASET v1.0 Category: Smart home light control ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LIGHTS 10
#define MAX_COMMANDS 100

typedef struct {
    char name[20];
    int status;
    int brightness;
} Light;

typedef struct {
    char command[20];
    int lightIndex;
    int brightness;
} Command;

Light lights[MAX_LIGHTS];
Command commands[MAX_COMMANDS];
int numLights, numCommands;

void init() {
    numLights = 0;
    numCommands = 0;
}

void addLight(char* name, int status, int brightness) {
    if (numLights >= MAX_LIGHTS) {
        printf("Error: Maximum number of lights reached!\n");
        return;
    }
    strcpy(lights[numLights].name, name);
    lights[numLights].status = status;
    lights[numLights].brightness = brightness;
    numLights++;
}

void addCommand(char* command, int lightIndex, int brightness) {
    if (numCommands >= MAX_COMMANDS) {
        printf("Error: Maximum number of commands reached!\n");
        return;
    }
    strcpy(commands[numCommands].command, command);
    commands[numCommands].lightIndex = lightIndex;
    commands[numCommands].brightness = brightness;
    numCommands++;
}

void executeCommand(int index) {
    Light* light = &lights[commands[index].lightIndex];
    if (commands[index].brightness == -1) {
        light->status =!light->status;
    } else {
        light->brightness = commands[index].brightness;
    }
}

int main() {
    init();
    addLight("Living Room Lamp", 0, 50);
    addLight("Kitchen Light", 1, 100);
    addCommand("Turn on living room lamp", 0, -1);
    addCommand("Turn off kitchen light", 1, -1);
    addCommand("Dim living room lamp", 0, 25);
    int choice;
    while (1) {
        printf("1. Add light\n");
        printf("2. Add command\n");
        printf("3. Execute command\n");
        printf("4. Exit\n");
        scanf("%d", &choice);
        switch (choice) {
        case 1:
            addLight("Bedroom Lamp", 0, 30);
            break;
        case 2:
            addCommand("Turn on bedroom lamp", 2, -1);
            break;
        case 3:
            int index;
            printf("Enter command index: ");
            scanf("%d", &index);
            executeCommand(index);
            break;
        case 4:
            exit(0);
        default:
            printf("Invalid choice!\n");
        }
    }
    return 0;
}