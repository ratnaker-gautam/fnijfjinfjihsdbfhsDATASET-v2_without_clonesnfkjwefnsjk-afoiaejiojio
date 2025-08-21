//Code Llama-13B DATASET v1.0 Category: Smart home light control ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <stdbool.h>
#include <stdint.h>

#define NUM_LIGHTS 5

typedef struct {
    int id;
    char name[20];
    bool state;
    time_t last_change;
} light_t;

void print_lights(light_t* lights) {
    printf("------------------------------------\n");
    for (int i = 0; i < NUM_LIGHTS; i++) {
        printf("Light %d: %s (%s)\n", lights[i].id, lights[i].name, lights[i].state ? "on" : "off");
    }
    printf("------------------------------------\n");
}

void update_lights(light_t* lights) {
    for (int i = 0; i < NUM_LIGHTS; i++) {
        lights[i].last_change = time(NULL);
    }
}

void toggle_light(light_t* lights, int id) {
    for (int i = 0; i < NUM_LIGHTS; i++) {
        if (lights[i].id == id) {
            lights[i].state = !lights[i].state;
            break;
        }
    }
}

void light_loop(light_t* lights) {
    while (true) {
        update_lights(lights);
        print_lights(lights);
        for (int i = 0; i < NUM_LIGHTS; i++) {
            if (lights[i].state) {
                toggle_light(lights, i);
            }
        }
        sleep(1);
    }
}

int main() {
    light_t lights[NUM_LIGHTS] = {
        { 1, "Kitchen Light", false },
        { 2, "Living Room Light", false },
        { 3, "Bedroom Light", false },
        { 4, "Bathroom Light", false },
        { 5, "Hallway Light", false },
    };

    light_loop(lights);

    return 0;
}