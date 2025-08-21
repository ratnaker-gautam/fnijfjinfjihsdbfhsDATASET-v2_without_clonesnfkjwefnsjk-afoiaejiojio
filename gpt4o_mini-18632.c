//GPT-4o-mini DATASET v1.0 Category: Smart home light control ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LIGHTS 10
#define MAX_NAME_LENGTH 50

typedef enum {
    OFF,
    ON
} LightState;

typedef struct {
    char name[MAX_NAME_LENGTH];
    LightState state;
    int brightness; // 0 to 100
    int colorTemperature; // 2700K to 6500K
} SmartLight;

void displayLights(SmartLight lights[], int count) {
    printf("\nCurrent Smart Lights Status:\n");
    for (int i = 0; i < count; i++) {
        printf("Light %d: %s | State: %s | Brightness: %d%% | Color Temperature: %dK\n", 
                i + 1, lights[i].name, lights[i].state == ON ? "ON" : "OFF", 
                lights[i].brightness, lights[i].colorTemperature);
    }
    printf("\n");
}

void toggleLight(SmartLight* light) {
    light->state = (light->state == ON) ? OFF : ON;
}

void setBrightness(SmartLight* light, int brightness) {
    if (brightness >= 0 && brightness <= 100) {
        light->brightness = brightness;
        printf("Brightness of %s set to %d%%.\n", light->name, light->brightness);
    } else {
        printf("Invalid brightness value. Must be between 0 and 100.\n");
    }
}

void setColorTemperature(SmartLight* light, int temperature) {
    if (temperature >= 2700 && temperature <= 6500) {
        light->colorTemperature = temperature;
        printf("Color temperature of %s set to %dK.\n", light->name, light->colorTemperature);
    } else {
        printf("Invalid color temperature value. Must be between 2700K and 6500K.\n");
    }
}

void initializeLights(SmartLight lights[], int count) {
    for (int i = 0; i < count; i++) {
        snprintf(lights[i].name, MAX_NAME_LENGTH, "Light %d", i + 1);
        lights[i].state = OFF;
        lights[i].brightness = 0;
        lights[i].colorTemperature = 2700; // Default warm light
    }
}

int main() {
    SmartLight lights[MAX_LIGHTS];
    int lightCount = MAX_LIGHTS;
    char command[MAX_NAME_LENGTH];
    int number, value;

    initializeLights(lights, lightCount);
    
    while (1) {
        displayLights(lights, lightCount);
        printf("Enter command (toggle, brightness, temperature, exit): ");
        scanf("%s", command);

        if (strcmp(command, "exit") == 0) {
            printf("Exiting the Smart Home Light Control System.\n");
            break;
        } else if (strcmp(command, "toggle") == 0) {
            printf("Enter light number to toggle (1 - %d): ", lightCount);
            scanf("%d", &number);
            if (number >= 1 && number <= lightCount) {
                toggleLight(&lights[number - 1]);
                printf("%s has been toggled.\n", lights[number - 1].name);
            } else {
                printf("Invalid light number.\n");
            }
        } else if (strcmp(command, "brightness") == 0) {
            printf("Enter light number to set brightness (1 - %d): ", lightCount);
            scanf("%d", &number);
            if (number >= 1 && number <= lightCount) {
                printf("Enter brightness level (0 - 100): ");
                scanf("%d", &value);
                setBrightness(&lights[number - 1], value);
            } else {
                printf("Invalid light number.\n");
            }
        } else if (strcmp(command, "temperature") == 0) {
            printf("Enter light number to set color temperature (1 - %d): ", lightCount);
            scanf("%d", &number);
            if (number >= 1 && number <= lightCount) {
                printf("Enter color temperature (2700 - 6500K): ");
                scanf("%d", &value);
                setColorTemperature(&lights[number - 1], value);
            } else {
                printf("Invalid light number.\n");
            }
        } else {
            printf("Unknown command. Please try again.\n");
        }
    }

    return 0;
}