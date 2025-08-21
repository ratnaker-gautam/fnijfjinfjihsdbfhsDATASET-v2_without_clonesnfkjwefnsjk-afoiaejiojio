//GPT-4o-mini DATASET v1.0 Category: Smart home light control ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_LIGHTS 10

// Light structure to store properties of each light
typedef struct {
    char name[20];
    int state; // 0 for OFF, 1 for ON
} Light;

// Function to initialize lights
void initializeLights(Light lights[], int count) {
    for (int i = 0; i < count; i++) {
        sprintf(lights[i].name, "Light %d", i + 1);
        lights[i].state = 0; // All lights start OFF
    }
}

// Function to display the status of the lights
void displayLights(Light lights[], int count) {
    printf("\nCurrent Light Status:\n");
    for (int i = 0; i < count; i++) {
        printf("%s: %s\n", lights[i].name, lights[i].state ? "ON" : "OFF");
    }
}

// Function to turn on a light
void turnOnLight(Light *light) {
    light->state = 1;
    printf("%s turned ON\n", light->name);
}

// Function to turn off a light
void turnOffLight(Light *light) {
    light->state = 0;
    printf("%s turned OFF\n", light->name);
}

// Function to toggle a light's state
void toggleLight(Light *light) {
    light->state = !light->state;
    printf("%s toggled %s\n", light->name, light->state ? "ON" : "OFF");
}

// Main control function for the smart home light system
void controlLightSystem() {
    Light lights[MAX_LIGHTS];
    int lightCount = MAX_LIGHTS;
    char command[30];

    initializeLights(lights, lightCount);
    
    while (1) {
        displayLights(lights, lightCount);
        printf("\nEnter command (on, off, toggle [1-%d], or exit): ", lightCount);
        fgets(command, sizeof(command), stdin);
        
        // Remove newline character from the command
        command[strcspn(command, "\n")] = 0;

        if (strcmp(command, "exit") == 0) {
            printf("Exiting the light control system...\n");
            break;
        } else if (strncmp(command, "on", 2) == 0) {
            int index = atoi(&command[3]) - 1;
            if (index >= 0 && index < lightCount) {
                turnOnLight(&lights[index]);
            } else {
                printf("Invalid light number.\n");
            }
        } else if (strncmp(command, "off", 3) == 0) {
            int index = atoi(&command[4]) - 1;
            if (index >= 0 && index < lightCount) {
                turnOffLight(&lights[index]);
            } else {
                printf("Invalid light number.\n");
            }
        } else if (strncmp(command, "toggle", 6) == 0) {
            int index = atoi(&command[7]) - 1;
            if (index >= 0 && index < lightCount) {
                toggleLight(&lights[index]);
            } else {
                printf("Invalid light number.\n");
            }
        } else {
            printf("Unknown command. Please try again.\n");
        }
        
        sleep(1); // Adding a little delay for better readability of output
    }
}

int main() {
    printf("Welcome to the Smart Home Light Control System!\n");
    controlLightSystem();
    return 0;
}