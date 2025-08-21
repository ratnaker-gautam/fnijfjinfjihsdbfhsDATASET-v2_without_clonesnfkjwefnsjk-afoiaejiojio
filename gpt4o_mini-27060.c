//GPT-4o-mini DATASET v1.0 Category: Smart home light control ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define MAX_LIGHTS 10

typedef enum { OFF, ON } LightState;

typedef struct {
    char name[20];
    LightState state;
} SmartLight;

SmartLight lights[MAX_LIGHTS];
int lightCount = 0;

void initializeLights() {
    strcpy(lights[0].name, "Living Room");
    lights[0].state = OFF;
    lightCount++;

    strcpy(lights[1].name, "Kitchen");
    lights[1].state = OFF;
    lightCount++;

    strcpy(lights[2].name, "Bedroom");
    lights[2].state = OFF;
    lightCount++;
}

void displayLights() {
    printf("Current States of Smart Lights:\n");
    for (int i = 0; i < lightCount; i++) {
        printf("%s: %s\n", lights[i].name, lights[i].state == ON ? "ON" : "OFF");
    }
    printf("\n");
}

void toggleLight(char *name) {
    for (int i = 0; i < lightCount; i++) {
        if (strcmp(lights[i].name, name) == 0) {
            lights[i].state = (lights[i].state == ON) ? OFF : ON;
            printf("Toggling the light in the %s...\n", name);
            return;
        }
    }
    printf("Light named \"%s\" not found in the house. How perplexing!\n", name);
}

void turnOnLight(char *name) {
    for (int i = 0; i < lightCount; i++) {
        if (strcmp(lights[i].name, name) == 0) {
            lights[i].state = ON;
            printf("The light in the %s is now ON.\n", name);
            return;
        }
    }
    printf("Light named \"%s\" not found, yet my mind was so certain.\n", name);
}

void turnOffLight(char *name) {
    for (int i = 0; i < lightCount; i++) {
        if (strcmp(lights[i].name, name) == 0) {
            lights[i].state = OFF;
            printf("The light in the %s has been extinguished.\n", name);
            return;
        }
    }
    printf("Alas! The light named \"%s\" is not within our reach.\n", name);
}

void readCommand() {
    char command[50], lightName[20];
    printf("Enter a command: ");
    fgets(command, sizeof(command), stdin);
    command[strcspn(command, "\n")] = '\0'; // Remove newline character

    if (sscanf(command, "toggle %s", lightName) == 1) {
        toggleLight(lightName);
    } else if (sscanf(command, "turn on %s", lightName) == 1) {
        turnOnLight(lightName);
    } else if (sscanf(command, "turn off %s", lightName) == 1) {
        turnOffLight(lightName);
    } else if (strcmp(command, "status") == 0) {
        displayLights();
    } else if (strcmp(command, "quit") == 0) {
        printf("Leaving the illumination control to the shadows...\n");
        exit(0);
    } else {
        printf("The command remains obscured in the fog of the unknown...\n");
    }
}

int main() {
    initializeLights();
    printf("Greetings! Welcome to the Sherlock Holmes Smart Light Control.\n");
    printf("I shall help you illuminate your abode with great discernment.\n");

    while (1) {
        readCommand();
    }

    return 0;
}