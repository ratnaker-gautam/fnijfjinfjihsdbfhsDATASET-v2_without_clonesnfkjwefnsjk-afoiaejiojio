//GPT-4o-mini DATASET v1.0 Category: Smart home light control ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LIGHTS 10
#define NAME_LENGTH 50

typedef enum {
    OFF,
    ON,
    DIMMED
} LightStatus;

typedef struct {
    char name[NAME_LENGTH];
    LightStatus status;
    int brightness; // Range from 0 to 100
} SmartLight;

SmartLight lights[MAX_LIGHTS];
int lightCount = 0;

void initializeLights() {
    for (int i = 0; i < MAX_LIGHTS; i++) {
        lights[i].status = OFF;
        lights[i].brightness = 0;
        snprintf(lights[i].name, NAME_LENGTH, "Light %d", i + 1);
    }
}

void addNewLight(const char *name) {
    if (lightCount < MAX_LIGHTS) {
        strncpy(lights[lightCount].name, name, NAME_LENGTH);
        lights[lightCount].status = OFF;
        lights[lightCount].brightness = 0;
        lightCount++;
        printf("Added %s successfully!\n", name);
    } else {
        printf("Maximum number of lights reached.\n");
    }
}

void turnOnLight(int index) {
    if (index < 0 || index >= lightCount) {
        printf("Invalid light index.\n");
        return;
    }
    lights[index].status = ON;
    lights[index].brightness = 100;
    printf("%s is now ON.\n", lights[index].name);
}

void turnOffLight(int index) {
    if (index < 0 || index >= lightCount) {
        printf("Invalid light index.\n");
        return;
    }
    lights[index].status = OFF;
    lights[index].brightness = 0;
    printf("%s is now OFF.\n", lights[index].name);
}

void dimLight(int index, int brightness) {
    if (index < 0 || index >= lightCount) {
        printf("Invalid light index.\n");
        return;
    }
    if (brightness < 0 || brightness > 100) {
        printf("Brightness value must be in the range 0 to 100.\n");
        return;
    }
    lights[index].status = DIMMED;
    lights[index].brightness = brightness;
    printf("%s is dimmed to %d%%.\n", lights[index].name, brightness);
}

void listLights() {
    printf("\nCurrent Lights Status:\n");
    for (int i = 0; i < lightCount; i++) {
        printf("%d. %s - Status: %s, Brightness: %d%%\n", i + 1, 
               lights[i].name, 
               lights[i].status == OFF ? "OFF" : (lights[i].status == ON ? "ON" : "DIMMED"), 
               lights[i].brightness);
    }
}

void controlLight() {
    int choice, index, brightness;
    while (1) {
        printf("\nChoose an option:\n");
        printf("1. Turn ON a light\n");
        printf("2. Turn OFF a light\n");
        printf("3. Dim a light\n");
        printf("4. List all lights\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter light index (1-%d): ", lightCount);
                scanf("%d", &index);
                turnOnLight(index - 1);
                break;
            case 2:
                printf("Enter light index (1-%d): ", lightCount);
                scanf("%d", &index);
                turnOffLight(index - 1);
                break;
            case 3:
                printf("Enter light index (1-%d): ", lightCount);
                scanf("%d", &index);
                printf("Enter brightness (0-100): ");
                scanf("%d", &brightness);
                dimLight(index - 1, brightness);
                break;
            case 4:
                listLights();
                break;
            case 5:
                printf("Exiting light control...\n");
                return;
            default:
                printf("Invalid choice. Try again.\n");
        }
    }
}

int main() {
    initializeLights();
    addNewLight("Living Room Light");
    addNewLight("Bedroom Light");
    addNewLight("Kitchen Light");
    
    controlLight();
    
    return 0;
}