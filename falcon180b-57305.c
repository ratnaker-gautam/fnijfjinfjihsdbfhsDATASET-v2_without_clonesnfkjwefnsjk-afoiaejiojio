//Falcon-180B DATASET v1.0 Category: Smart home light control ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdarg.h>
#include <stdbool.h>
#include <math.h>
#include <time.h>

#define MAX_LIGHTS 10
#define LIGHT_ON 1
#define LIGHT_OFF 0

typedef struct {
    char name[20];
    int status;
    int brightness;
} Light;

Light lights[MAX_LIGHTS];
int numLights = 0;

void addLight(char* name) {
    strcpy(lights[numLights].name, name);
    lights[numLights].status = LIGHT_OFF;
    lights[numLights].brightness = 0;
    numLights++;
}

void removeLight(int index) {
    memmove(&lights[index], &lights[index+1], sizeof(Light) * (numLights - index - 1));
    numLights--;
}

void turnOnLight(int index) {
    lights[index].status = LIGHT_ON;
    lights[index].brightness = 100;
}

void turnOffLight(int index) {
    lights[index].status = LIGHT_OFF;
    lights[index].brightness = 0;
}

void setBrightness(int index, int value) {
    lights[index].brightness = value;
}

void printLights() {
    printf("Name\tStatus\tBrightness\n");
    for (int i = 0; i < numLights; i++) {
        printf("%s\t%d\t%d\n", lights[i].name, lights[i].status, lights[i].brightness);
    }
}

int main() {
    addLight("Living Room");
    addLight("Bedroom");
    addLight("Kitchen");
    addLight("Bathroom");

    printLights();

    turnOnLight(0);
    setBrightness(0, 50);

    printLights();

    turnOffLight(1);

    printLights();

    removeLight(2);

    printLights();

    return 0;
}