//GPT-4o-mini DATASET v1.0 Category: Smart home light control ; Style: intelligent
#include <stdio.h>
#include <string.h>

#define MAX_LIGHTS 10

typedef enum { OFF, ON } LightState;
typedef struct {
    int id;
    LightState state;
    int brightness; // 0-100
    char color[20]; // e.g., "Red", "Blue", "Green", etc.
} SmartLight;

SmartLight lights[MAX_LIGHTS];

void initializeLights() {
    for (int i = 0; i < MAX_LIGHTS; i++) {
        lights[i].id = i + 1;
        lights[i].state = OFF;
        lights[i].brightness = 0;
        strcpy(lights[i].color, "White");
    }
}

void displayMenu() {
    printf("Smart Home Light Control\n");
    printf("=========================\n");
    printf("1. Turn On Light\n");
    printf("2. Turn Off Light\n");
    printf("3. Set Brightness\n");
    printf("4. Change Color\n");
    printf("5. Display Light Status\n");
    printf("6. Exit\n");
    printf("=========================\n");
    printf("Choose an option: ");
}

void turnOnLight(int id) {
    if (id < 1 || id > MAX_LIGHTS) {
        printf("Invalid light ID!\n");
        return;
    }
    lights[id - 1].state = ON;
    lights[id - 1].brightness = 100;  // Default brightness
    printf("Light %d turned ON.\n", id);
}

void turnOffLight(int id) {
    if (id < 1 || id > MAX_LIGHTS) {
        printf("Invalid light ID!\n");
        return;
    }
    lights[id - 1].state = OFF;
    lights[id - 1].brightness = 0;  // Set brightness to 0 when off
    printf("Light %d turned OFF.\n", id);
}

void setBrightness(int id, int brightness) {
    if (id < 1 || id > MAX_LIGHTS) {
        printf("Invalid light ID!\n");
        return;
    }
    if (brightness < 0 || brightness > 100) {
        printf("Brightness must be between 0 and 100!\n");
        return;
    }
    lights[id - 1].brightness = brightness;
    if (lights[id - 1].state == OFF) {
        lights[id - 1].state = ON; // Automatically turn on if brightness is set
    }
    printf("Light %d brightness set to %d.\n", id, brightness);
}

void changeColor(int id, const char *color) {
    if (id < 1 || id > MAX_LIGHTS) {
        printf("Invalid light ID!\n");
        return;
    }
    strcpy(lights[id - 1].color, color);
    if (lights[id - 1].state == OFF) {
        lights[id - 1].state = ON; // Automatically turn on if color is changed
    }
    printf("Light %d color changed to %s.\n", id, color);
}

void displayLightStatus() {
    printf("Light Status:\n");
    for (int i = 0; i < MAX_LIGHTS; i++) {
        printf("Light %d: ", lights[i].id);
        printf("State: %s, ", lights[i].state == ON ? "ON" : "OFF");
        printf("Brightness: %d, ", lights[i].brightness);
        printf("Color: %s\n", lights[i].color);
    }
}

int main() {
    initializeLights();
    int choice, id, brightness;
    char color[20];

    while (1) {
        displayMenu();
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                printf("Enter light ID to turn ON: ");
                scanf("%d", &id);
                turnOnLight(id);
                break;
            case 2:
                printf("Enter light ID to turn OFF: ");
                scanf("%d", &id);
                turnOffLight(id);
                break;
            case 3:
                printf("Enter light ID to set brightness: ");
                scanf("%d", &id);
                printf("Enter brightness (0-100): ");
                scanf("%d", &brightness);
                setBrightness(id, brightness);
                break;
            case 4:
                printf("Enter light ID to change color: ");
                scanf("%d", &id);
                printf("Enter color: ");
                scanf("%s", color);
                changeColor(id, color);
                break;
            case 5:
                displayLightStatus();
                break;
            case 6:
                printf("Exiting...\n");
                return 0;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }
    return 0;
}