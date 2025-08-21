//GPT-4o-mini DATASET v1.0 Category: Smart home light control ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LIGHTS 10
#define DESCRIPTION_LENGTH 50

typedef enum {
    OFF, ON
} LightStatus;

typedef struct {
    char name[DESCRIPTION_LENGTH];
    LightStatus status;
    int brightness; // 0 to 100
} SmartLight;

SmartLight lights[MAX_LIGHTS];
int lightCount = 0;

void addLight(const char* name) {
    if (lightCount < MAX_LIGHTS) {
        strcpy(lights[lightCount].name, name);
        lights[lightCount].status = OFF;
        lights[lightCount].brightness = 0;
        lightCount++;
        printf("Light '%s' added successfully.\n", name);
    } else {
        printf("Cannot add more lights. Maximum limit reached.\n");
    }
}

void toggleLight(const char* name) {
    for (int i = 0; i < lightCount; i++) {
        if (strcmp(lights[i].name, name) == 0) {
            lights[i].status = (lights[i].status == OFF) ? ON : OFF;
            printf("Light '%s' is now %s.\n", name, lights[i].status == ON ? "ON" : "OFF");
            return;
        }
    }
    printf("Light '%s' not found.\n", name);
}

void setBrightness(const char* name, int brightness) {
    for (int i = 0; i < lightCount; i++) {
        if (strcmp(lights[i].name, name) == 0) {
            if (brightness >= 0 && brightness <= 100) {
                lights[i].brightness = brightness;
                printf("Brightness of '%s' set to %d%%.\n", name, brightness);
            } else {
                printf("Brightness value must be between 0 and 100.\n");
            }
            return;
        }
    }
    printf("Light '%s' not found.\n", name);
}

void showLightStatus(const char* name) {
    for (int i = 0; i < lightCount; i++) {
        if (strcmp(lights[i].name, name) == 0) {
            printf("Light '%s': Status: %s, Brightness: %d%%\n", 
                   name, lights[i].status == ON ? "ON" : "OFF", lights[i].brightness);
            return;
        }
    }
    printf("Light '%s' not found.\n", name);
}

void listAllLights() {
    if (lightCount == 0) {
        printf("No lights found.\n");
        return;
    }
    printf("List of lights:\n");
    for (int i = 0; i < lightCount; i++) {
        printf("  - %s: Status: %s, Brightness: %d%%\n",
               lights[i].name, lights[i].status == ON ? "ON" : "OFF", lights[i].brightness);
    }
}

void randomLightControl() {
    srand(time(NULL));
    for (int i = 0; i < lightCount; i++) {
        if (rand() % 2) {
            toggleLight(lights[i].name);
            setBrightness(lights[i].name, rand() % 101);
        }
    }
}

int main() {
    addLight("Living Room");
    addLight("Bedroom");
    addLight("Kitchen");
    
    listAllLights();

    toggleLight("Living Room");
    setBrightness("Living Room", 75);
    
    toggleLight("Bedroom");
    setBrightness("Bedroom", 50);

    showLightStatus("Living Room");
    showLightStatus("Bedroom");
    
    randomLightControl();

    printf("\nFinal Light States:\n");
    listAllLights();

    return 0;
}