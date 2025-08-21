//GEMINI-pro DATASET v1.0 Category: Smart home light control ; Style: grateful
#include <stdbool.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_LIGHTS 10

typedef struct {
    char name[20];
    bool state;
} light;

light lights[MAX_LIGHTS];
int num_lights = 0;

void add_light(char *name) {
    if (num_lights >= MAX_LIGHTS) {
        printf("Error: Too many lights!\n");
        return;
    }

    strcpy(lights[num_lights].name, name);
    lights[num_lights].state = false;
    num_lights++;
}

void toggle_light(char *name) {
    for (int i = 0; i < num_lights; i++) {
        if (strcmp(lights[i].name, name) == 0) {
            lights[i].state = !lights[i].state;
            printf("%s is now %s\n", name, lights[i].state ? "on" : "off");
            return;
        }
    }

    printf("Error: Light %s not found!\n", name);
}

void print_lights() {
    printf("Lights:\n");
    for (int i = 0; i < num_lights; i++) {
        printf("  %s: %s\n", lights[i].name, lights[i].state ? "on" : "off");
    }
}

int main() {
    // Initialize the lights

    add_light("Living Room");
    add_light("Kitchen");
    add_light("Bedroom");

    // Toggle the lights

    toggle_light("Living Room");
    toggle_light("Bedroom");

    // Print the lights

    print_lights();

    return 0;
}