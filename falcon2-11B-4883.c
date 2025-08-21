//Falcon2-11B DATASET v1.0 Category: Smart home light control ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LEN 256

typedef struct {
    char* name;
    int on;
} Light;

void initLights(Light* lights, int numLights) {
    for (int i = 0; i < numLights; i++) {
        lights[i].name = (char*)malloc(MAX_LEN);
        lights[i].on = 0;
    }
}

void printLights(Light* lights, int numLights) {
    for (int i = 0; i < numLights; i++) {
        printf("%s (%d)\n", lights[i].name, lights[i].on);
    }
}

void setLightOn(Light* lights, int numLights, char* name) {
    for (int i = 0; i < numLights; i++) {
        if (strcmp(lights[i].name, name) == 0) {
            lights[i].on = 1;
            printf("Light '%s' turned on.\n", name);
            return;
        }
    }
    printf("Light '%s' not found.\n", name);
}

void setLightOff(Light* lights, int numLights, char* name) {
    for (int i = 0; i < numLights; i++) {
        if (strcmp(lights[i].name, name) == 0) {
            lights[i].on = 0;
            printf("Light '%s' turned off.\n", name);
            return;
        }
    }
    printf("Light '%s' not found.\n", name);
}

int main() {
    Light lights[100];
    initLights(lights, 10);

    setLightOn(lights, 10, "Living Room");
    setLightOff(lights, 10, "Kitchen");

    printLights(lights, 10);

    setLightOn(lights, 10, "Living Room");
    printLights(lights, 10);

    setLightOff(lights, 10, "Living Room");
    printLights(lights, 10);

    return 0;
}