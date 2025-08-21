//GPT-4o-mini DATASET v1.0 Category: Smart home light control ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_LIGHTS 10
#define LIGHT_NAME_LENGTH 20

typedef struct {
    char name[LIGHT_NAME_LENGTH];
    bool isOn;
} SmartLight;

typedef struct {
    SmartLight lights[MAX_LIGHTS];
    int count;
} SmartHome;

void initializeSmartHome(SmartHome *home) {
    home->count = 0;
}

bool addLight(SmartHome *home, const char *name) {
    if (home->count < MAX_LIGHTS) {
        strncpy(home->lights[home->count].name, name, LIGHT_NAME_LENGTH);
        home->lights[home->count].isOn = false;
        home->count++;
        return true;
    }
    return false;
}

void turnOnLight(SmartHome *home, const char *name) {
    for (int i = 0; i < home->count; i++) {
        if (strcmp(home->lights[i].name, name) == 0) {
            home->lights[i].isOn = true;
            printf("Light '%s' is turned ON.\n", name);
            return;
        }
    }
    printf("Light '%s' not found!\n", name);
}

void turnOffLight(SmartHome *home, const char *name) {
    for (int i = 0; i < home->count; i++) {
        if (strcmp(home->lights[i].name, name) == 0) {
            home->lights[i].isOn = false;
            printf("Light '%s' is turned OFF.\n", name);
            return;
        }
    }
    printf("Light '%s' not found!\n", name);
}

void queryLight(SmartHome *home, const char *name) {
    for (int i = 0; i < home->count; i++) {
        if (strcmp(home->lights[i].name, name) == 0) {
            printf("Light '%s' is currently %s.\n", name, home->lights[i].isOn ? "ON" : "OFF");
            return;
        }
    }
    printf("Light '%s' not found!\n", name);
}

void listLights(SmartHome *home) {
    printf("Available Lights:\n");
    for (int i = 0; i < home->count; i++) {
        printf("- %s: %s\n", home->lights[i].name, home->lights[i].isOn ? "ON" : "OFF");
    }
}

int main() {
    SmartHome home;
    initializeSmartHome(&home);

    addLight(&home, "Living Room");
    addLight(&home, "Kitchen");
    addLight(&home, "Bedroom");
    addLight(&home, "Bathroom");

    int choice;
    char lightName[LIGHT_NAME_LENGTH];

    do {
        printf("\n--- Smart Home Light Control ---\n");
        printf("1. Turn ON a light\n");
        printf("2. Turn OFF a light\n");
        printf("3. Query a light's status\n");
        printf("4. List all lights\n");
        printf("5. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter light name to turn ON: ");
                scanf("%s", lightName);
                turnOnLight(&home, lightName);
                break;
            case 2:
                printf("Enter light name to turn OFF: ");
                scanf("%s", lightName);
                turnOffLight(&home, lightName);
                break;
            case 3:
                printf("Enter light name to query: ");
                scanf("%s", lightName);
                queryLight(&home, lightName);
                break;
            case 4:
                listLights(&home);
                break;
            case 5:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid option. Please try again.\n");
        }
    } while (choice != 5);

    return 0;
}