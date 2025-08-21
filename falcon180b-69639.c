//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_LIGHTS 4
#define RED_LIGHT 1
#define YELLOW_LIGHT 2
#define GREEN_LIGHT 3
#define PEDESTRIAN_LIGHT 4

// Function prototypes
void init_lights(int lights[]);
void print_lights(int lights[]);
void change_light(int *light, int new_state);
void advance_lights(int lights[]);

// Global variables
int lights[NUM_LIGHTS];
int current_light = 0;
int pedestrian_request = 0;
int emergency_vehicle_detected = 0;

int main() {
    srand(time(NULL));
    init_lights(lights);
    while (1) {
        advance_lights(lights);
        print_lights(lights);
        if (emergency_vehicle_detected) {
            change_light(&lights[current_light], RED_LIGHT);
            emergency_vehicle_detected = 0;
        }
        if (pedestrian_request) {
            change_light(&lights[current_light], YELLOW_LIGHT);
            pedestrian_request = 0;
        }
    }
    return 0;
}

void init_lights(int lights[]) {
    for (int i = 0; i < NUM_LIGHTS; i++) {
        lights[i] = RED_LIGHT;
    }
}

void print_lights(int lights[]) {
    for (int i = 0; i < NUM_LIGHTS; i++) {
        printf("%d ", lights[i]);
    }
    printf("\n");
}

void change_light(int *light, int new_state) {
    if (*light!= new_state) {
        *light = new_state;
        printf("Light changed to %d\n", new_state);
    }
}

void advance_lights(int lights[]) {
    for (int i = 0; i < NUM_LIGHTS - 1; i++) {
        if (lights[i] == GREEN_LIGHT) {
            change_light(&lights[i], YELLOW_LIGHT);
        } else if (lights[i] == YELLOW_LIGHT) {
            change_light(&lights[i], RED_LIGHT);
        } else if (lights[i] == RED_LIGHT) {
            change_light(&lights[i], GREEN_LIGHT);
        }
    }
    current_light = (current_light + 1) % NUM_LIGHTS;
}