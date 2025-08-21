//Falcon-180B DATASET v1.0 Category: Smart home light control ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define NUM_LIGHTS 4

typedef struct {
    char name[50];
    bool isOn;
    bool isDimmable;
} Light;

Light lights[NUM_LIGHTS] = {
    {"Living Room", true, true},
    {"Kitchen", false, true},
    {"Bedroom", false, false},
    {"Bathroom", false, false}
};

void printLights() {
    printf("Current light settings:\n");
    for (int i = 0; i < NUM_LIGHTS; i++) {
        printf("Light %d: %s\n", i + 1, lights[i].name);
        printf("Is on: %s\n", lights[i].isOn? "Yes" : "No");
        printf("Is dimmable: %s\n\n", lights[i].isDimmable? "Yes" : "No");
    }
}

void turnLightOn(int lightNumber) {
    if (lightNumber >= 0 && lightNumber < NUM_LIGHTS) {
        lights[lightNumber].isOn = true;
        printf("Turning on light %d: %s\n", lightNumber + 1, lights[lightNumber].name);
    } else {
        printf("Invalid light number.\n");
    }
}

void turnLightOff(int lightNumber) {
    if (lightNumber >= 0 && lightNumber < NUM_LIGHTS) {
        lights[lightNumber].isOn = false;
        printf("Turning off light %d: %s\n", lightNumber + 1, lights[lightNumber].name);
    } else {
        printf("Invalid light number.\n");
    }
}

void dimLight(int lightNumber, int level) {
    if (lightNumber >= 0 && lightNumber < NUM_LIGHTS) {
        if (lights[lightNumber].isDimmable) {
            lights[lightNumber].isOn = true;
            printf("Dimming light %d: %s to level %d\n", lightNumber + 1, lights[lightNumber].name, level);
        } else {
            printf("Light %d: %s is not dimmable.\n", lightNumber + 1, lights[lightNumber].name);
        }
    } else {
        printf("Invalid light number.\n");
    }
}

int main() {
    printLights();

    turnLightOn(0);
    dimLight(1, 50);
    turnLightOff(2);
    dimLight(3, 25);

    printLights();

    return 0;
}