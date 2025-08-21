//GPT-4o-mini DATASET v1.0 Category: Smart home light control ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

// Light states
typedef enum {
    OFF,
    ON,
    DIM,
} LightState;

// Structure to represent a smart light
typedef struct {
    char name[30];
    LightState state;
    int brightness; // 0 to 100
} SmartLight;

// Function to initialize a smart light
void initializeLight(SmartLight *light, const char *name) {
    strcpy(light->name, name);
    light->state = OFF;
    light->brightness = 0; // Start with the light off
}

// Function to turn the light on
void turnOnLight(SmartLight *light, int brightness) {
    light->state = ON;
    light->brightness = brightness > 100 ? 100 : brightness < 0 ? 0 : brightness;
    printf("%s is now ON with brightness set to %d%%.\n", light->name, light->brightness);
}

// Function to turn the light off
void turnOffLight(SmartLight *light) {
    light->state = OFF;
    light->brightness = 0;
    printf("%s is now OFF.\n", light->name);
}

// Function to dim the light
void dimLight(SmartLight *light, int decrease) {
    if (light->state == ON) {
        light->brightness -= decrease;
        if (light->brightness < 0) {
            light->brightness = 0;
        }
        printf("%s has been dimmed to %d%%.\n", light->name, light->brightness);
    } else {
        printf("Can't dim, %s is OFF.\n", light->name);
    }
}

// Function to brighten the light
void brightenLight(SmartLight *light, int increase) {
    if (light->state == ON) {
        light->brightness += increase;
        if (light->brightness > 100) {
            light->brightness = 100;
        }
        printf("%s has been brightened to %d%%.\n", light->name, light->brightness);
    } else {
        printf("Can't brighten, %s is OFF.\n", light->name);
    }
}

// Function to display the current state of the light
void displayLightState(SmartLight *light) {
    if (light->state == OFF) {
        printf("%s is currently OFF.\n", light->name);
    } else {
        printf("%s is currently ON at %d%% brightness.\n", light->name, light->brightness);
    }
}

// Function to run the light control program
void runLightControl(SmartLight *light) {
    char command[30];
    int value;

    printf("Welcome to your peaceful smart light control.\n");
    printf("Type 'help' to see available commands.\n");

    while (1) {
        printf("\nEnter a command for %s: ", light->name);
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0; // Remove trailing newline

        if (strcmp(command, "on") == 0) {
            printf("Enter brightness (1-100): ");
            scanf("%d", &value);
            getchar(); // Clear the newline
            turnOnLight(light, value);
        } else if (strcmp(command, "off") == 0) {
            turnOffLight(light);
        } else if (strcmp(command, "dim") == 0) {
            printf("Enter dim value (1-100): ");
            scanf("%d", &value);
            getchar(); // Clear the newline
            dimLight(light, value);
        } else if (strcmp(command, "brighten") == 0) {
            printf("Enter brighten value (1-100): ");
            scanf("%d", &value);
            getchar(); // Clear the newline
            brightenLight(light, value);
        } else if (strcmp(command, "state") == 0) {
            displayLightState(light);
        } else if (strcmp(command, "help") == 0) {
            printf("Available commands: on, off, dim, brighten, state, help, exit.\n");
        } else if (strcmp(command, "exit") == 0) {
            printf("Exiting light control. Peace and tranquility!\n");
            break;
        } else {
            printf("Unknown command. Type 'help' for a list of commands.\n");
        }
    }
}

int main() {
    SmartLight livingRoomLight;
    initializeLight(&livingRoomLight, "Living Room Light");
    runLightControl(&livingRoomLight);
    return 0;
}