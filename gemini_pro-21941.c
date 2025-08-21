//GEMINI-pro DATASET v1.0 Category: Smart home light control ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_LIGHTS 10
#define MAX_NAME_LEN 20

typedef struct {
    char name[MAX_NAME_LEN];
    bool state;
} light_t;

light_t lights[MAX_LIGHTS];
int num_lights = 0;

void add_light(char *name) {
    if (num_lights >= MAX_LIGHTS) {
        printf("Error: Too many lights.\n");
        return;
    }

    strcpy(lights[num_lights].name, name);
    lights[num_lights].state = false;
    num_lights++;
}

void print_lights() {
    for (int i = 0; i < num_lights; i++) {
        printf("%s: %s\n", lights[i].name, lights[i].state ? "On" : "Off");
    }
}

void toggle_light(char *name) {
    for (int i = 0; i < num_lights; i++) {
        if (strcmp(lights[i].name, name) == 0) {
            lights[i].state = !lights[i].state;
            break;
        }
    }
}

int main() {
    add_light("Living Room");
    add_light("Kitchen");
    add_light("Bedroom");

    print_lights();

    toggle_light("Living Room");
    toggle_light("Bedroom");

    print_lights();

    return 0;
}