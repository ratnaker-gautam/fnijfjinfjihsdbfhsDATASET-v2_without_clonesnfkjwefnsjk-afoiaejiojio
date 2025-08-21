//GPT-4o-mini DATASET v1.0 Category: Smart home light control ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <unistd.h>

#define MAX_LIGHTS 10
#define NAME_LENGTH 20

typedef struct {
    char name[NAME_LENGTH];
    bool status; // true for ON, false for OFF
} Light;

typedef struct {
    Light lights[MAX_LIGHTS];
    int count;
} SmartHome;

void initSmartHome(SmartHome *home) {
    home->count = 0;
    printf("Smart Home Initialized. Ready to take control of lights!\n");
}

bool addLight(SmartHome *home, const char *lightName) {
    if (home->count < MAX_LIGHTS) {
        strncpy(home->lights[home->count].name, lightName, NAME_LENGTH);
        home->lights[home->count].status = false; // Initially OFF
        home->count++;
        printf("Added light: %s\n", lightName);
        return true;
    }
    printf("Cannot add more lights. Limit reached.\n");
    return false;
}

void toggleLight(Light *light) {
    light->status = !light->status; // Toggle status
    const char *status = light->status ? "ON" : "OFF";
    printf("The light '%s' is now %s\n", light->name, status);
}

void showLightStatus(SmartHome *home) {
    printf("\nCurrent Status of Lights:\n");
    for (int i = 0; i < home->count; i++) {
        const char *status = home->lights[i].status ? "ON" : "OFF";
        printf("Light: %s, Status: %s\n", home->lights[i].name, status);
    }
    printf("\n");
}

void controlLights(SmartHome *home) {
    char command[50];
    printf("Enter command to control lights (toggle <light_name> / status / exit):\n");
    while (true) {
        printf("> ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0; // Remove newline

        if (strcmp(command, "exit") == 0) {
            printf("Exiting control. Goodbye!\n");
            break;
        }
        if (strcmp(command, "status") == 0) {
            showLightStatus(home);
            continue;
        }

        // Parse toggle command
        char *action = strtok(command, " ");
        char *lightName = strtok(NULL, " ");
        
        if (action && lightName && strcmp(action, "toggle") == 0) {
            bool found = false;
            for (int i = 0; i < home->count; i++) {
                if (strcasecmp(home->lights[i].name, lightName) == 0) {
                    toggleLight(&home->lights[i]);
                    found = true;
                    break;
                }
            }
            if (!found) {
                printf("Light '%s' not found!\n", lightName);
            }
        } else {
            printf("Invalid command! Try 'toggle <light_name>', 'status', or 'exit'.\n");
        }
    }
}

int main() {
    SmartHome home;
    initSmartHome(&home);

    // Adding lights to the smart home
    addLight(&home, "Living Room");
    addLight(&home, "Bedroom");
    addLight(&home, "Kitchen");
    addLight(&home, "Bathroom");
    addLight(&home, "Garage");

    // Control lights via user input
    controlLights(&home);

    return 0;
}