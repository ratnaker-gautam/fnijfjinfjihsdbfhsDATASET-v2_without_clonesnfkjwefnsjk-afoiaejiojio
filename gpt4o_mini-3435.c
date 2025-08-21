//GPT-4o-mini DATASET v1.0 Category: Smart home light control ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LIGHTS 10

typedef struct {
    int id;
    char name[50];
    int intensity;
    int status; // 0: off, 1: on
} Light;

void initLights(Light lights[], int count) {
    for (int i = 0; i < count; i++) {
        lights[i].id = i + 1;
        sprintf(lights[i].name, "Light %d", lights[i].id);
        lights[i].intensity = 0; // Default off
        lights[i].status = 0;     // Default off
    }
}

void toggleLight(Light *light) {
    if (light->status == 0) {
        light->status = 1;
        light->intensity = 100; // Turn on with full intensity
        printf("%s is now ON with intensity %d%%\n", light->name, light->intensity);
    } else {
        light->status = 0;
        light->intensity = 0; // Turn off
        printf("%s is now OFF\n", light->name);
    }
}

void changeIntensity(Light *light, int intensity) {
    if (light->status == 1) {
        if (intensity >= 0 && intensity <= 100) {
            light->intensity = intensity;
            printf("Changed %s intensity to %d%%\n", light->name, light->intensity);
        } else {
            printf("Invalid intensity value! Must be between 0 and 100.\n");
        }
    } else {
        printf("Cannot change intensity. %s is OFF.\n", light->name);
    }
}

void displayLights(Light lights[], int count) {
    for (int i = 0; i < count; i++) {
        printf("ID: %d | Name: %s | Status: %s | Intensity: %d%%\n", 
            lights[i].id, lights[i].name, 
            lights[i].status ? "ON" : "OFF", 
            lights[i].intensity);
    }
}

int main() {
    Light lights[MAX_LIGHTS];
    initLights(lights, MAX_LIGHTS);

    int choice, id, intensity;
    while (1) {
        printf("\nSmart Home Light Control\n");
        printf("1. Toggle Light\n");
        printf("2. Change Light Intensity\n");
        printf("3. Display Lights Status\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter Light ID to toggle: ");
                scanf("%d", &id);
                if (id < 1 || id > MAX_LIGHTS) {
                    printf("Invalid Light ID!\n");
                } else {
                    toggleLight(&lights[id - 1]);
                }
                break;

            case 2:
                printf("Enter Light ID to change intensity: ");
                scanf("%d", &id);
                if (id < 1 || id > MAX_LIGHTS) {
                    printf("Invalid Light ID!\n");
                } else {
                    printf("Enter new intensity (0-100): ");
                    scanf("%d", &intensity);
                    changeIntensity(&lights[id - 1], intensity);
                }
                break;

            case 3:
                displayLights(lights, MAX_LIGHTS);
                break;

            case 4:
                printf("Exiting Smart Home Light Control.\n");
                exit(0);

            default:
                printf("Invalid choice. Please try again.\n");
                break;
        }
    }

    return 0;
}