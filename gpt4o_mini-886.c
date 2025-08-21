//GPT-4o-mini DATASET v1.0 Category: Smart home light control ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define LIGHT_ON "The light is ON! 💡"
#define LIGHT_OFF "The light is OFF! 🔌"
#define MAX_DEVICES 10
#define BUFFER_SIZE 256

typedef struct {
    char name[50];
    int status; // 0 for OFF, 1 for ON
} SmartLight;

void initializeLights(SmartLight lights[], int count) {
    for (int i = 0; i < count; i++) {
        snprintf(lights[i].name, sizeof(lights[i].name), "Living Room Light %d", i + 1);
        lights[i].status = 0; // Initialize status to OFF
    }
}

void toggleLight(SmartLight *light) {
    light->status = !light->status; // Toggle status
}

void displayStatus(SmartLight lights[], int count) {
    printf("🕯️ Current Light Status 🕯️\n");
    for (int i = 0; i < count; i++) {
        printf("%s: %s\n", lights[i].name, lights[i].status ? LIGHT_ON : LIGHT_OFF);
    }
}

void listCommands() {
    printf("\nInstructions for control:\n");
    printf("1. 'on <light_name>' - Turn on a light\n");
    printf("2. 'off <light_name>' - Turn off a light\n");
    printf("3. 'status' - Show current light status\n");
    printf("4. 'exit' - Exit the program\n\n");
}

int findLight(SmartLight lights[], int count, const char *name) {
    for (int i = 0; i < count; i++) {
        if (strcmp(lights[i].name, name) == 0) {
            return i; // Found the light
        }
    }
    return -1; // Not found
}

int main() {
    SmartLight lights[MAX_DEVICES];
    int totalLights = 3; // Define total lights
    char command[BUFFER_SIZE];

    initializeLights(lights, totalLights);
    printf("Welcome to the Smart Home Light Control System! 🌟\n");
    listCommands();

    while (1) {
        printf(">>> Enter command: ");
        if (fgets(command, sizeof(command), stdin) == NULL) {
            perror("Failed to read command");
            continue;
        }

        // Remove newline character from command
        command[strcspn(command, "\n")] = 0;

        if (strcmp(command, "exit") == 0) {
            printf("Exiting the Smart Home Light Control System. Goodbye! 👋\n");
            break;
        } else if (strncmp(command, "on ", 3) == 0) {
            char *lightName = command + 3;
            int index = findLight(lights, totalLights, lightName);
            if (index != -1) {
                toggleLight(&lights[index]);
                printf("🔆 %s has been turned ON! 🔆\n", lightName);
            } else {
                printf("⚠️ Error: Light named '%s' not found!\n", lightName);
            }
        } else if (strncmp(command, "off ", 4) == 0) {
            char *lightName = command + 4;
            int index = findLight(lights, totalLights, lightName);
            if (index != -1) {
                toggleLight(&lights[index]);
                printf("🔇 %s has been turned OFF! 🔇\n", lightName);
            } else {
                printf("⚠️ Error: Light named '%s' not found!\n", lightName);
            }
        } else if (strcmp(command, "status") == 0) {
            displayStatus(lights, totalLights);
        } else {
            printf("❓ Unknown command! Please try again.\n");
            listCommands();
        }
    }

    return 0;
}