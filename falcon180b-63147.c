//Falcon-180B DATASET v1.0 Category: Smart home light control ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Define the maximum number of lights that can be controlled
#define MAX_LIGHTS 10

// Define the structure for each light
typedef struct {
    char name[20];
    bool isOn;
} Light;

// Define the global array of lights
Light lights[MAX_LIGHTS];

// Function to initialize the lights
void initLights() {
    int i;
    for (i = 0; i < MAX_LIGHTS; i++) {
        lights[i].isOn = false;
        sprintf(lights[i].name, "Light %d", i + 1);
    }
}

// Function to turn on/off a specific light
void toggleLight(int lightId) {
    if (lightId >= 0 && lightId < MAX_LIGHTS) {
        lights[lightId].isOn =!lights[lightId].isOn;
        printf("Light %s %s.\n", lights[lightId].name, lights[lightId].isOn? "turned on" : "turned off");
    } else {
        printf("Invalid light ID.\n");
    }
}

// Function to turn on/off all lights
void toggleAllLights() {
    int i;
    for (i = 0; i < MAX_LIGHTS; i++) {
        lights[i].isOn =!lights[i].isOn;
    }
    printf("All lights %s.\n", lights[0].isOn? "turned on" : "turned off");
}

// Function to print the current status of all lights
void printLightStatus() {
    int i;
    for (i = 0; i < MAX_LIGHTS; i++) {
        printf("Light %s: %s\n", lights[i].name, lights[i].isOn? "on" : "off");
    }
}

int main() {
    initLights();
    int choice;
    while (true) {
        printf("Choose an option:\n");
        printf("1. Turn on/off a specific light\n");
        printf("2. Turn on/off all lights\n");
        printf("3. Print light status\n");
        printf("4. Exit\n");
        scanf("%d", &choice);
        switch (choice) {
        case 1:
            int lightId;
            printf("Enter light ID (0-9): ");
            scanf("%d", &lightId);
            toggleLight(lightId);
            break;
        case 2:
            toggleAllLights();
            break;
        case 3:
            printLightStatus();
            break;
        case 4:
            exit(0);
        default:
            printf("Invalid choice.\n");
        }
    }
    return 0;
}