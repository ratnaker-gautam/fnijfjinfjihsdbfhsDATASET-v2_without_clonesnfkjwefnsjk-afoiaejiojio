//GPT-4o-mini DATASET v1.0 Category: Smart home light control ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <signal.h>

#define MAX_LIGHTS 10
#define LIGHT_ON "ON"
#define LIGHT_OFF "OFF"

typedef struct {
    char name[20];
    char state[4]; // "ON" or "OFF"
} SmartLight;

SmartLight lights[MAX_LIGHTS];
int lightCount = 0;

void addLight(const char *name) {
    if (lightCount < MAX_LIGHTS) {
        strncpy(lights[lightCount].name, name, sizeof(lights[lightCount].name) - 1);
        strcpy(lights[lightCount].state, LIGHT_OFF);
        lightCount++;
        printf("Added light: %s\n", name);
    } else {
        printf("Max lights reached. Cannot add more.\n");
    }
}

void toggleLight(const char *name) {
    for (int i = 0; i < lightCount; i++) {
        if (strcmp(lights[i].name, name) == 0) {
            if (strcmp(lights[i].state, LIGHT_ON) == 0) {
                strcpy(lights[i].state, LIGHT_OFF);
                printf("Switched off: %s\n", lights[i].name);
            } else {
                strcpy(lights[i].state, LIGHT_ON);
                printf("Switched on: %s\n", lights[i].name);
            }
            return;
        }
    }
    printf("Light with name %s not found.\n", name);
}

void printLights() {
    printf("Current light states:\n");
    for (int i = 0; i < lightCount; i++) {
        printf("%s: %s\n", lights[i].name, lights[i].state);
    }
}

void signalHandler(int signal) {
    printf("Exiting the Smart Light Control Program.\n");
    exit(0);
}

int main() {
    // Register signal handler for cleanup on exit
    signal(SIGINT, signalHandler);

    // Adding lights
    addLight("LivingRoom");
    addLight("Kitchen");
    addLight("Bedroom");
    addLight("Hallway");
    addLight("Garage");

    char command[50];
    char lightName[20];

    printf("Smart Light Control is running... (Press Ctrl+C to exit)\n");

    while (1) {
        printf("Enter command (toggle <light_name>, status, exit): ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0; // Remove newline character from the command

        if (strncmp(command, "toggle", 6) == 0) {
            sscanf(command, "toggle %s", lightName);
            toggleLight(lightName);
        } else if (strcmp(command, "status") == 0) {
            printLights();
        } else if (strcmp(command, "exit") == 0) {
            printf("Exiting...\n");
            break;
        } else {
            printf("Unknown command. Please try again.\n");
        }
    }

    return 0;
}