//Falcon-180B DATASET v1.0 Category: Smart home light control ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_LIGHTS 10

typedef struct {
    char name[20];
    bool on;
} light_t;

light_t lights[MAX_LIGHTS];
int num_lights = 0;

void add_light(char *name) {
    if (num_lights >= MAX_LIGHTS) {
        printf("Error: Maximum number of lights reached.\n");
        return;
    }

    strcpy(lights[num_lights].name, name);
    lights[num_lights].on = false;

    num_lights++;
}

void toggle_light(char *name) {
    int i;

    for (i = 0; i < num_lights; i++) {
        if (strcmp(lights[i].name, name) == 0) {
            lights[i].on =!lights[i].on;

            if (lights[i].on) {
                printf("Light '%s' turned on.\n", name);
            } else {
                printf("Light '%s' turned off.\n", name);
            }

            return;
        }
    }

    printf("Light '%s' not found.\n", name);
}

void turn_all_lights_on() {
    int i;

    for (i = 0; i < num_lights; i++) {
        lights[i].on = true;
    }

    printf("All lights turned on.\n");
}

void turn_all_lights_off() {
    int i;

    for (i = 0; i < num_lights; i++) {
        lights[i].on = false;
    }

    printf("All lights turned off.\n");
}

int main() {
    add_light("Living room");
    add_light("Kitchen");
    add_light("Bedroom");

    toggle_light("Living room");
    toggle_light("Kitchen");

    turn_all_lights_on();

    toggle_light("Bedroom");

    turn_all_lights_off();

    return 0;
}