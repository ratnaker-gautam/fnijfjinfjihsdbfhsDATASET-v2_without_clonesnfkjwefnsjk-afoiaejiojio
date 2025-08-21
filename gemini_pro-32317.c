//GEMINI-pro DATASET v1.0 Category: Smart home light control ; Style: immersive
// Welcome to the immersive smart home experience!

// Prepare the canvas, our smart home's interface
#include <stdio.h>
#include <stdlib.h>

// Define our smart home's lighting system
struct Light {
    char *name;
    int brightness;
    int state; // 0 for off, 1 for on
};

// Create our smart home's lighting system
struct Light lights[] = {
    {"Living Room", 50, 0},
    {"Kitchen", 75, 0},
    {"Bedroom", 25, 0}
};

// Set the scene for our immersive smart home experience
void printScene() {
    printf("\n--- Smart Home Interface ---\n\n");
    printf("Lights:\n");
    for (int i = 0; i < sizeof(lights) / sizeof(lights[0]); i++) {
        printf(" - %s: %s, Brightness: %d\n", lights[i].name, lights[i].state ? "ON" : "OFF", lights[i].brightness);
    }
    printf("\n");
}

// The core of our smart home experience - the light controller
void controlLight(char *lightName, int action) {
    for (int i = 0; i < sizeof(lights) / sizeof(lights[0]); i++) {
        if (strcmp(lights[i].name, lightName) == 0) {
            if (action == 1) { // Turn on the light
                lights[i].state = 1;
                printf("Turning %s light ON\n", lightName);
            } else if (action == 2) { // Turn off the light
                lights[i].state = 0;
                printf("Turning %s light OFF\n", lightName);
            } else if (action == 3) { // Adjust the brightness of the light
                int newBrightness;
                printf("Enter new brightness (0-100): ");
                scanf("%d", &newBrightness);
                if (newBrightness >= 0 && newBrightness <= 100) {
                    lights[i].brightness = newBrightness;
                    printf("Brightness of %s light set to %d\n", lightName, newBrightness);
                } else {
                    printf("Invalid brightness value!\n");
                }
            }
            break;
        }
    }
}

// The command center for our smart home experience
int main() {
    int choice;

    while (1) {
        printScene();

        printf("\n--- Command Center ---\n");
        printf("1. Turn on light\n");
        printf("2. Turn off light\n");
        printf("3. Adjust light brightness\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                char lightNameOn[20];
                printf("Enter light name to turn ON: ");
                scanf("%s", lightNameOn);
                controlLight(lightNameOn, 1);
                break;
            case 2:
                char lightNameOff[20];
                printf("Enter light name to turn OFF: ");
                scanf("%s", lightNameOff);
                controlLight(lightNameOff, 2);
                break;
            case 3:
                char lightNameAdjust[20];
                printf("Enter light name to adjust brightness: ");
                scanf("%s", lightNameAdjust);
                controlLight(lightNameAdjust, 3);
                break;
            case 4:
                printf("Exiting smart home experience...\n");
                return 0;
            default:
                printf("Invalid choice!\n");
                break;
        }
    }

    return 0;
}