//GPT-4o-mini DATASET v1.0 Category: Smart home light control ; Style: inquisitive
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_LIGHTS 10

typedef struct {
    char name[30];
    int status; // 0 for OFF, 1 for ON
    int brightness; // 0 (off) to 100 (full brightness)
    char color[20]; // Light color
} Light;

void initializeLights(Light lights[], int count) {
    for (int i = 0; i < count; i++) {
        snprintf(lights[i].name, sizeof(lights[i].name), "Light %d", i + 1);
        lights[i].status = 0; // Initially OFF
        lights[i].brightness = 0; // Initially at 0 brightness
        strcpy(lights[i].color, "White"); // Default color is white
    }
}

void displayLights(Light lights[], int count) {
    for (int i = 0; i < count; i++) {
        printf("Name: %s | Status: %s | Brightness: %d | Color: %s\n",
               lights[i].name,
               lights[i].status ? "ON" : "OFF",
               lights[i].brightness,
               lights[i].color);
    }
}

void turnOnLight(Light* light) {
    light->status = 1;
    printf("%s is now ON.\n", light->name);
}

void turnOffLight(Light* light) {
    light->status = 0;
    light->brightness = 0; // Reset brightness when turning off
    printf("%s is now OFF.\n", light->name);
}

void adjustBrightness(Light* light, int brightness) {
    if (brightness < 0 || brightness > 100) {
        printf("Brightness must be between 0 and 100.\n");
    } else {
        light->brightness = brightness;
        printf("Brightness of %s set to %d.\n", light->name, light->brightness);
    }
}

void changeColor(Light* light, const char* color) {
    strncpy(light->color, color, sizeof(light->color) - 1);
    light->color[sizeof(light->color) - 1] = '\0'; // Ensure null-termination
    printf("Color of %s changed to %s.\n", light->name, light->color);
}

int main() {
    Light lights[MAX_LIGHTS];
    initializeLights(lights, MAX_LIGHTS);
    
    int choice, lightNumber, brightness;
    char color[20];

    do {
        printf("\nSmart Home Light Control:\n");
        printf("1. Display Lights\n");
        printf("2. Turn On Light\n");
        printf("3. Turn Off Light\n");
        printf("4. Adjust Brightness\n");
        printf("5. Change Color\n");
        printf("0. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                displayLights(lights, MAX_LIGHTS);
                break;
            case 2:
                printf("Enter the light number to turn on (1-%d): ", MAX_LIGHTS);
                scanf("%d", &lightNumber);
                if (lightNumber >= 1 && lightNumber <= MAX_LIGHTS) {
                    turnOnLight(&lights[lightNumber - 1]);
                } else {
                    printf("Invalid light number!\n");
                }
                break;
            case 3:
                printf("Enter the light number to turn off (1-%d): ", MAX_LIGHTS);
                scanf("%d", &lightNumber);
                if (lightNumber >= 1 && lightNumber <= MAX_LIGHTS) {
                    turnOffLight(&lights[lightNumber - 1]);
                } else {
                    printf("Invalid light number!\n");
                }
                break;
            case 4:
                printf("Enter the light number to adjust brightness (1-%d): ", MAX_LIGHTS);
                scanf("%d", &lightNumber);
                if (lightNumber >= 1 && lightNumber <= MAX_LIGHTS) {
                    printf("Enter brightness level (0-100): ");
                    scanf("%d", &brightness);
                    adjustBrightness(&lights[lightNumber - 1], brightness);
                } else {
                    printf("Invalid light number!\n");
                }
                break;
            case 5:
                printf("Enter the light number to change color (1-%d): ", MAX_LIGHTS);
                scanf("%d", &lightNumber);
                if (lightNumber >= 1 && lightNumber <= MAX_LIGHTS) {
                    printf("Enter new color: ");
                    scanf("%s", color); // Read the new color
                    changeColor(&lights[lightNumber - 1], color);
                } else {
                    printf("Invalid light number!\n");
                }
                break;
            case 0:
                printf("Exiting the Smart Home Light Control System!\n");
                break;
            default:
                printf("Invalid choice! Please try again.\n");
                break;
        }
    } while (choice != 0);

    return 0;
}