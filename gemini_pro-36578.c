//GEMINI-pro DATASET v1.0 Category: Smart home light control ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LIGHTS 10

typedef struct {
    int id;
    char *name;
    int state;  // 0 = off, 1 = on
} light;

light lights[MAX_LIGHTS];

void print_lights() {
    for (int i = 0; i < MAX_LIGHTS; i++) {
        printf("%d: %s (%s)\n", lights[i].id, lights[i].name, lights[i].state ? "on" : "off");
    }
}

void toggle_light(int id) {
    if (id < 0 || id >= MAX_LIGHTS) {
        printf("Invalid light ID: %d\n", id);
        return;
    }

    lights[id].state = !lights[id].state;
    printf("Light %d is now %s\n", lights[id].id, lights[id].state ? "on" : "off");
}

void turn_on_all() {
    for (int i = 0; i < MAX_LIGHTS; i++) {
        lights[i].state = 1;
    }

    printf("All lights are now on\n");
}

void turn_off_all() {
    for (int i = 0; i < MAX_LIGHTS; i++) {
        lights[i].state = 0;
    }

    printf("All lights are now off\n");
}

int main() {
    // Initialize the lights
    for (int i = 0; i < MAX_LIGHTS; i++) {
        lights[i].id = i;
        lights[i].name = malloc(16);
        sprintf(lights[i].name, "Light %d", i);
        lights[i].state = 0;
    }

    // Print the initial state of the lights
    print_lights();

    // Toggle light 3
    toggle_light(3);

    // Turn on all lights
    turn_on_all();

    // Turn off all lights
    turn_off_all();

    // Free the memory allocated for the light names
    for (int i = 0; i < MAX_LIGHTS; i++) {
        free(lights[i].name);
    }

    return 0;
}