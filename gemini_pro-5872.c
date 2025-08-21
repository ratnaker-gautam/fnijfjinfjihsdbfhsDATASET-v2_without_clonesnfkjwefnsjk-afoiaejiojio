//GEMINI-pro DATASET v1.0 Category: Smart home light control ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LIGHTS 10

typedef struct {
    char name[32];
    int state; // 0 = off, 1 = on
} light_t;

light_t lights[MAX_LIGHTS];

void init_lights() {
    for (int i = 0; i < MAX_LIGHTS; i++) {
        strcpy(lights[i].name, "Light ");
        sprintf(lights[i].name + 6, "%d", i);
        lights[i].state = 0;
    }
}

void print_lights() {
    for (int i = 0; i < MAX_LIGHTS; i++) {
        printf("%s: %s\n", lights[i].name, lights[i].state ? "on" : "off");
    }
}

void turn_on_light(char *name) {
    for (int i = 0; i < MAX_LIGHTS; i++) {
        if (strcmp(lights[i].name, name) == 0) {
            lights[i].state = 1;
            return;
        }
    }
    printf("Light %s not found\n", name);
}

void turn_off_light(char *name) {
    for (int i = 0; i < MAX_LIGHTS; i++) {
        if (strcmp(lights[i].name, name) == 0) {
            lights[i].state = 0;
            return;
        }
    }
    printf("Light %s not found\n", name);
}

int main() {
    init_lights();
    print_lights();

    turn_on_light("Light 1");
    turn_on_light("Light 3");
    turn_off_light("Light 2");

    print_lights();

    return 0;
}