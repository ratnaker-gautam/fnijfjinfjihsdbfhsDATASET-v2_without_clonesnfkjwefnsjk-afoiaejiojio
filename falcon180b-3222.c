//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the number of traffic lights
#define NUM_LIGHTS 3

// Define the duration of each light state in milliseconds
#define RED_DURATION 5000
#define GREEN_DURATION 3000
#define YELLOW_DURATION 1000

// Define the light states
enum light_state {
    RED,
    GREEN,
    YELLOW
};

// Define the light structure
struct light {
    enum light_state state;
    int duration;
    int current_duration;
};

// Initialize the lights
void init_lights(struct light *lights) {
    for (int i = 0; i < NUM_LIGHTS; i++) {
        lights[i].state = RED;
        lights[i].duration = RED_DURATION;
        lights[i].current_duration = 0;
    }
}

// Update the current duration of a light
void update_duration(struct light *light) {
    if (light->state == RED) {
        light->current_duration += 10;
        if (light->current_duration >= light->duration) {
            light->state = GREEN;
            light->current_duration = 0;
        }
    } else if (light->state == GREEN) {
        light->current_duration += 10;
        if (light->current_duration >= light->duration) {
            light->state = YELLOW;
            light->current_duration = 0;
        }
    } else if (light->state == YELLOW) {
        light->current_duration += 10;
        if (light->current_duration >= light->duration) {
            light->state = RED;
            light->current_duration = 0;
        }
    }
}

// Print the current state of the lights
void print_lights(struct light *lights) {
    for (int i = 0; i < NUM_LIGHTS; i++) {
        switch (lights[i].state) {
            case RED:
                printf("Light %d is red\n", i + 1);
                break;
            case GREEN:
                printf("Light %d is green\n", i + 1);
                break;
            case YELLOW:
                printf("Light %d is yellow\n", i + 1);
                break;
            default:
                break;
        }
    }
}

// Simulate the traffic light controller
int main() {
    struct light lights[NUM_LIGHTS];
    init_lights(lights);

    while (1) {
        print_lights(lights);
        for (int i = 0; i < NUM_LIGHTS; i++) {
            update_duration(&lights[i]);
        }
        sleep(1);
    }

    return 0;
}