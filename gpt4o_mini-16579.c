//GPT-4o-mini DATASET v1.0 Category: Smart home light control ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_LIGHTS 10
#define MAX_NAME_LENGTH 20

typedef enum {
    OFF,
    ON
} LightState;

typedef struct {
    char name[MAX_NAME_LENGTH];
    LightState state;
} Light;

Light smartLights[MAX_LIGHTS];
int lightCount = 0;

void addLight(const char* name) {
    if (lightCount < MAX_LIGHTS) {
        strncpy(smartLights[lightCount].name, name, MAX_NAME_LENGTH - 1);
        smartLights[lightCount].name[MAX_NAME_LENGTH - 1] = '\0'; // Ensure null-termination
        smartLights[lightCount].state = OFF;
        lightCount++;
        printf("Light '%s' added to the system.\n", name);
    } else {
        printf("Maximum light limit reached. Cannot add more lights.\n");
    }
}

void toggleLight(const char* name) {
    for (int i = 0; i < lightCount; i++) {
        if (strcmp(smartLights[i].name, name) == 0) {
            smartLights[i].state = (smartLights[i].state == OFF) ? ON : OFF;
            printf("Light '%s' is now %s.\n", name, (smartLights[i].state == ON) ? "ON" : "OFF");
            return;
        }
    }
    printf("Light '%s' not found in the system.\n", name);
}

void listLights() {
    if (lightCount == 0) {
        printf("No lights in the system.\n");
        return;
    }
    printf("Smart Lights in the system:\n");
    for (int i = 0; i < lightCount; i++) {
        printf(" - %s: %s\n", smartLights[i].name, 
               (smartLights[i].state == ON) ? "ON" : "OFF");
    }
}

void initializeLights() {
    printf("Initializing Smart Home Light Control System...\n");
    addLight("Living Room");
    addLight("Kitchen");
    addLight("Bedroom");
    addLight("Bathroom");
    addLight("Garage");
    printf("Initialization complete. %d lights added.\n", lightCount);
}

int main() {
    char command[50];
    char lightName[MAX_NAME_LENGTH];

    initializeLights();

    while (1) {
        printf("Enter a command (list, toggle <light_name>, exit): ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0; // Remove newline character

        if (strncmp(command, "toggle", 6) == 0) {
            sscanf(command + 7, "%s", lightName);
            toggleLight(lightName);
        } else if (strcmp(command, "list") == 0) {
            listLights();
        } else if (strcmp(command, "exit") == 0) {
            printf("Exiting the Smart Home Light Control System. Goodbye!\n");
            break;
        } else {
            printf("Invalid command. Please try again.\n");
        }
    }

    return 0;
}