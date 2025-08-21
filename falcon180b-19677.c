//Falcon-180B DATASET v1.0 Category: Smart home light control ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_COMMAND_LENGTH 100
#define MAX_LIGHTS 10

typedef struct {
    char name[MAX_COMMAND_LENGTH];
    bool isOn;
} Light;

Light lights[MAX_LIGHTS];
int numLights = 0;

void addLight() {
    numLights++;
    lights[numLights - 1].isOn = false;
}

void removeLight(int index) {
    numLights--;
    if (index < numLights) {
        lights[index] = lights[numLights];
    }
}

void turnOn(int index) {
    lights[index].isOn = true;
    printf("Light %s turned on\n", lights[index].name);
}

void turnOff(int index) {
    lights[index].isOn = false;
    printf("Light %s turned off\n", lights[index].name);
}

void toggle(int index) {
    lights[index].isOn =!lights[index].isOn;
    if (lights[index].isOn) {
        printf("Light %s turned on\n", lights[index].name);
    } else {
        printf("Light %s turned off\n", lights[index].name);
    }
}

void setName(int index, char* newName) {
    strncpy(lights[index].name, newName, MAX_COMMAND_LENGTH);
    printf("Light name changed to %s\n", lights[index].name);
}

void printLights() {
    printf("Lights:\n");
    for (int i = 0; i < numLights; i++) {
        printf("%d. %s (%s)\n", i + 1, lights[i].name, lights[i].isOn? "on" : "off");
    }
}

int main() {
    addLight();
    addLight();

    setName(0, "Living Room Lamp");
    setName(1, "Bedroom Lamp");

    turnOn(0);
    turnOff(1);

    toggle(0);
    toggle(1);

    printLights();

    removeLight(1);

    printLights();

    return 0;
}