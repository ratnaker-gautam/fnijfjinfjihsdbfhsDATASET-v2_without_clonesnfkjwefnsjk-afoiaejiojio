//GEMINI-pro DATASET v1.0 Category: Smart home light control ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_LIGHTS 10

typedef struct {
    char *name;
    bool state;
} light_t;

light_t lights[MAX_LIGHTS];

void init_lights(void) {
    for (int i = 0; i < MAX_LIGHTS; i++) {
        lights[i].name = NULL;
        lights[i].state = false;
    }
}

void add_light(char *name) {
    for (int i = 0; i < MAX_LIGHTS; i++) {
        if (lights[i].name == NULL) {
            lights[i].name = strdup(name);
            lights[i].state = false;
            return;
        }
    }
    printf("Error: too many lights!\n");
}

void remove_light(char *name) {
    for (int i = 0; i < MAX_LIGHTS; i++) {
        if (lights[i].name != NULL && strcmp(lights[i].name, name) == 0) {
            free(lights[i].name);
            lights[i].name = NULL;
            lights[i].state = false;
            return;
        }
    }
    printf("Error: light not found!\n");
}

void toggle_light(char *name) {
    for (int i = 0; i < MAX_LIGHTS; i++) {
        if (lights[i].name != NULL && strcmp(lights[i].name, name) == 0) {
            lights[i].state = !lights[i].state;
            return;
        }
    }
    printf("Error: light not found!\n");
}

void print_lights(void) {
    for (int i = 0; i < MAX_LIGHTS; i++) {
        if (lights[i].name != NULL) {
            printf("%s: %s\n", lights[i].name, lights[i].state ? "ON" : "OFF");
        }
    }
}

int main(void) {
    init_lights();

    add_light("Living Room");
    add_light("Kitchen");
    add_light("Bedroom");

    toggle_light("Kitchen");

    print_lights();

    return 0;
}