//Code Llama-13B DATASET v1.0 Category: Smart home light control ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LIGHTS 10
#define MAX_NAME_LENGTH 32

typedef struct {
    char name[MAX_NAME_LENGTH];
    int state;
} Light;

void light_init(Light *light) {
    light->state = 0;
}

void light_set_name(Light *light, char *name) {
    strcpy(light->name, name);
}

void light_on(Light *light) {
    light->state = 1;
}

void light_off(Light *light) {
    light->state = 0;
}

void light_toggle(Light *light) {
    light->state = !light->state;
}

void light_print(Light *light) {
    printf("%s: %s\n", light->name, light->state ? "on" : "off");
}

int main(void) {
    Light lights[MAX_LIGHTS];
    int i;

    for (i = 0; i < MAX_LIGHTS; i++) {
        light_init(&lights[i]);
    }

    light_set_name(&lights[0], "Kitchen");
    light_set_name(&lights[1], "Living Room");
    light_set_name(&lights[2], "Bedroom");

    light_on(&lights[0]);
    light_on(&lights[1]);
    light_off(&lights[2]);

    for (i = 0; i < MAX_LIGHTS; i++) {
        light_print(&lights[i]);
    }

    light_toggle(&lights[0]);
    light_toggle(&lights[1]);
    light_toggle(&lights[2]);

    for (i = 0; i < MAX_LIGHTS; i++) {
        light_print(&lights[i]);
    }

    return 0;
}