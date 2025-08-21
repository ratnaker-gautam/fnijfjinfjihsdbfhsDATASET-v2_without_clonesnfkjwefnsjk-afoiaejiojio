//GPT-4o-mini DATASET v1.0 Category: Smart home light control ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <time.h>

#define MAX_LIGHTS 10
#define COMMAND_LENGTH 100

typedef struct {
    int id;
    char name[30];
    bool isOn;
    int brightness; // 0 to 100
} SmartLight;

SmartLight lights[MAX_LIGHTS];
int lightCount = 0;

void initializeLights() {
    for (int i = 0; i < MAX_LIGHTS; i++) {
        lights[i].id = i + 1;
        sprintf(lights[i].name, "Light-%d", i + 1);
        lights[i].isOn = false;
        lights[i].brightness = 0;
    }
    lightCount = MAX_LIGHTS;
}

void displayLights() {
    printf("\nCurrent Smart Lights Status:\n");
    for (int i = 0; i < lightCount; i++) {
        printf("ID: %d, Name: %s, Status: %s, Brightness: %d%%\n", 
                lights[i].id, lights[i].name, 
                lights[i].isOn ? "On" : "Off", 
                lights[i].brightness);
    }
}

void turnOnLight(int id) {
    if (id < 1 || id > lightCount) {
        printf("Invalid Light ID.\n");
        return;
    }
    lights[id - 1].isOn = true;
    lights[id - 1].brightness = 100; // Set to full brightness
    printf("%s has been turned ON.\n", lights[id - 1].name);
}

void turnOffLight(int id) {
    if (id < 1 || id > lightCount) {
        printf("Invalid Light ID.\n");
        return;
    }
    lights[id - 1].isOn = false;
    lights[id - 1].brightness = 0;
    printf("%s has been turned OFF.\n", lights[id - 1].name);
}

void setLightBrightness(int id, int brightness) {
    if (id < 1 || id > lightCount) {
        printf("Invalid Light ID.\n");
        return;
    }
    if (brightness < 0 || brightness > 100) {
        printf("Brightness must be between 0 and 100.\n");
        return;
    }
    lights[id - 1].brightness = brightness;
    printf("Brightness of %s set to %d%%.\n", lights[id - 1].name, brightness);
}

void respondToCommand(char *command) {
    char action[20];
    int id, brightness;

    if (sscanf(command, "%s %d", action, &id) == 2) {
        if (strcmp(action, "turnon") == 0) {
            turnOnLight(id);
        } else if (strcmp(action, "turnoff") == 0) {
            turnOffLight(id);
        } else if (strcmp(action, "setbrightness") == 0) {
            sscanf(command, "setbrightness %d %d", &id, &brightness);
            setLightBrightness(id, brightness);
        } else {
            printf("Unknown action: %s\n", action);
        }
    } else {
        printf("Invalid command format.\n");
    }
}

void getCommand() {
    char command[COMMAND_LENGTH];

    while (true) {
        printf("\nEnter command (turnon <id>, turnoff <id>, setbrightness <id> <value>, exit): ");
        fgets(command, COMMAND_LENGTH, stdin);
        command[strcspn(command, "\n")] = 0; // Remove newline character

        if (strcmp(command, "exit") == 0) {
            printf("Exiting Smart Home Light Control.\n");
            break;
        }

        respondToCommand(command);
    }
}

int main() {
    initializeLights();
    displayLights();
    getCommand();
    return 0;
}