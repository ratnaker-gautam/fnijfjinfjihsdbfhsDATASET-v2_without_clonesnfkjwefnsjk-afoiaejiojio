//GPT-4o-mini DATASET v1.0 Category: Smart home light control ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LIGHTS 10
#define LIGHT_ON 1
#define LIGHT_OFF 0
#define MAX_NAME_LENGTH 30

typedef struct {
    char name[MAX_NAME_LENGTH];
    int status;
} SmartLight;

SmartLight lights[MAX_LIGHTS];
int numberOfLights = 0;

void addLight(const char *name) {
    if (numberOfLights < MAX_LIGHTS) {
        strncpy(lights[numberOfLights].name, name, MAX_NAME_LENGTH);
        lights[numberOfLights].status = LIGHT_OFF; // Initialize new light as off
        numberOfLights++;
    } else {
        printf("Maximum number of lights reached.\n");
    }
}

void toggleLight(const char *name) {
    for (int i = 0; i < numberOfLights; i++) {
        if (strcmp(lights[i].name, name) == 0) {
            lights[i].status = !lights[i].status; // Toggle status
            printf("Light '%s' is now %s.\n", lights[i].name, lights[i].status ? "ON" : "OFF");
            return;
        }
    }
    printf("Light '%s' not found.\n", name);
}

void controlLights() {
    char command[50];
    char lightName[MAX_NAME_LENGTH];

    while (1) {
        printf("Enter command (add, toggle, list, exit) followed by light name if applicable: \n");
        fgets(command, sizeof(command), stdin);

        char *token = strtok(command, " \n");
        if (!token) { continue; }

        if (strcmp(token, "add") == 0) {
            token = strtok(NULL, " \n");
            if (token) {
                addLight(token);
                printf("Light '%s' added.\n", token);
            } else {
                printf("Please provide a name for the light.\n");
            }
        } else if (strcmp(token, "toggle") == 0) {
            token = strtok(NULL, " \n");
            if (token) {
                toggleLight(token);
            } else {
                printf("Please provide a name of the light to toggle.\n");
            }
        } else if (strcmp(token, "list") == 0) {
            printf("Available lights:\n");
            for (int i = 0; i < numberOfLights; i++) {
                printf("Light '%s' is %s.\n", lights[i].name, lights[i].status ? "ON" : "OFF");
            }
        } else if (strcmp(token, "exit") == 0) {
            printf("Exiting the smart home light control program.\n");
            break;
        } else {
            printf("Unknown command: %s\n", token);
        }
    }
}

void printWelcomeMessage() {
    printf("==================================\n");
    printf("Welcome to the Smart Home Light Control!\n");
    printf("You can add lights, toggle their status, or list all lights.\n");
    printf("Type 'exit' to quit the program.\n");
    printf("==================================\n");
}

int main() {
    printWelcomeMessage();
    controlLights();
    return 0;
}