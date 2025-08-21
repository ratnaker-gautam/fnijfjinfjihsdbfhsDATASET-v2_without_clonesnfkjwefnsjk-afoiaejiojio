//Falcon-180B DATASET v1.0 Category: Smart home light control ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LIGHTS 10

typedef struct {
    char name[32];
    int brightness;
} Light;

Light lights[MAX_LIGHTS];

void init() {
    for (int i = 0; i < MAX_LIGHTS; i++) {
        lights[i].brightness = 0;
    }
}

void setLight(char* name, int brightness) {
    for (int i = 0; i < MAX_LIGHTS; i++) {
        if (strcmp(lights[i].name, name) == 0) {
            lights[i].brightness = brightness;
            break;
        }
    }
}

void turnOnLight(char* name) {
    for (int i = 0; i < MAX_LIGHTS; i++) {
        if (strcmp(lights[i].name, name) == 0) {
            printf("Turning on %s...\n", name);
            lights[i].brightness = 100;
            break;
        }
    }
}

void turnOffLight(char* name) {
    for (int i = 0; i < MAX_LIGHTS; i++) {
        if (strcmp(lights[i].name, name) == 0) {
            printf("Turning off %s...\n", name);
            lights[i].brightness = 0;
            break;
        }
    }
}

void dimLight(char* name, int brightness) {
    for (int i = 0; i < MAX_LIGHTS; i++) {
        if (strcmp(lights[i].name, name) == 0) {
            printf("Dimming %s to %d%%...\n", name, brightness);
            lights[i].brightness = brightness;
            break;
        }
    }
}

void status() {
    printf("Light status:\n");
    for (int i = 0; i < MAX_LIGHTS; i++) {
        if (lights[i].brightness > 0) {
            printf("%s: %d%%\n", lights[i].name, lights[i].brightness);
        }
    }
}

int main() {
    init();
    setLight("Living Room", 50);
    setLight("Kitchen", 75);
    setLight("Bedroom", 25);
    turnOnLight("Living Room");
    turnOnLight("Bedroom");
    status();
    dimLight("Living Room", 25);
    turnOffLight("Bedroom");
    status();
    return 0;
}