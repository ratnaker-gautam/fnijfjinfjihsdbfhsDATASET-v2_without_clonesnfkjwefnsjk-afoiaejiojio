//GPT-4o-mini DATASET v1.0 Category: Smart home light control ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>

#define MAX_LIGHTS 10
#define MAX_NAME_LENGTH 20

typedef enum {
    OFF,
    ON
} LightState;

typedef struct {
    char name[MAX_NAME_LENGTH];
    LightState state;
    int brightness; // 0 to 100
} SmartLight;

SmartLight lights[MAX_LIGHTS];
int light_count = 0;

void addLight(const char *name) {
    if (light_count < MAX_LIGHTS) {
        strncpy(lights[light_count].name, name, MAX_NAME_LENGTH - 1);
        lights[light_count].state = OFF;
        lights[light_count].brightness = 0;
        light_count++;
        printf("Added light: %s\n", name);
    } else {
        printf("Cannot add more lights. Max limit reached: %d\n", MAX_LIGHTS);
    }
}

void toggleLight(const char *name) {
    for (int i = 0; i < light_count; i++) {
        if (strcmp(lights[i].name, name) == 0) {
            lights[i].state = lights[i].state == ON ? OFF : ON;
            printf("Toggled light: %s to %s\n", lights[i].name, lights[i].state == ON ? "ON" : "OFF");
            return;
        }
    }
    printf("Light not found: %s\n", name);
}

void setBrightness(const char *name, int brightness) {
    if (brightness < 0 || brightness > 100) {
        printf("Brightness must be between 0 and 100.\n");
        return;
    }
    for (int i = 0; i < light_count; i++) {
        if (strcmp(lights[i].name, name) == 0) {
            lights[i].brightness = brightness;
            if (lights[i].state == OFF) {
                printf("Light %s is off. Turning it on before changing brightness.\n", name);
                lights[i].state = ON;
            }
            printf("Set brightness of light %s to %d%%\n", lights[i].name, brightness);
            return;
        }
    }
    printf("Light not found: %s\n", name);
}

void displayLightStatus() {
    printf("\nCurrent Light Status:\n");
    for (int i = 0; i < light_count; i++) {
        printf("%s: %s, Brightness: %d%%\n", lights[i].name,
            lights[i].state == ON ? "ON" : "OFF", lights[i].brightness);
    }
}

void simulateLighting() {
    char command[256];
    while (1) {
        displayLightStatus();
        printf("Enter a command (add, toggle, set <name> <brightness>, exit): ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0; // Remove newline
        
        if (strncmp(command, "add ", 4) == 0) {
            addLight(command + 4);
        } else if (strncmp(command, "toggle ", 7) == 0) {
            toggleLight(command + 7);
        } else if (strncmp(command, "set ", 4) == 0) {
            char name[MAX_NAME_LENGTH];
            int brightness;
            sscanf(command + 4, "%s %d", name, &brightness);
            setBrightness(name, brightness);
        } else if (strcmp(command, "exit") == 0) {
            printf("Exiting smart light control system.\n");
            break;
        } else {
            printf("Unknown command. Please try again.\n");
        }

        sleep(1); // Just to simulate real-time interaction
    }
}

int main() {
    addLight("Living Room");
    addLight("Bedroom");
    addLight("Kitchen");
    
    printf("Welcome to the Smart Home Light Control System!\n");
    simulateLighting();

    return 0;
}