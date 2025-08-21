//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define NUM_LANES 4
#define RED_LIGHT 0
#define GREEN_LIGHT 1
#define YELLOW_LIGHT 2
#define PED_GREEN 3

// Function prototypes
void init_lights(int lights[]);
void set_light(int lane, int light_state);
void change_lights(int current_time);
void cross_pedestrians(int current_time);
void print_lights(int lights[]);

// Global variables
int lights[NUM_LANES]; // Array to store current state of lights
int current_time = 0; // Current time in seconds

int main() {
    init_lights(lights); // Initialize all lights to red
    while (1) {
        change_lights(current_time); // Change lights based on current time
        cross_pedestrians(current_time); // Allow pedestrians to cross
        current_time++; // Increment time
        printf("\n");
        print_lights(lights); // Print current state of lights
        printf("\n");
        sleep(1); // Pause for 1 second
    }
    return 0;
}

void init_lights(int lights[]) {
    for (int i = 0; i < NUM_LANES; i++) {
        lights[i] = RED_LIGHT;
    }
}

void set_light(int lane, int light_state) {
    lights[lane] = light_state;
}

void change_lights(int current_time) {
    for (int i = 0; i < NUM_LANES; i++) {
        if (lights[i] == RED_LIGHT) {
            if (current_time % 5 == 0) {
                set_light(i, GREEN_LIGHT);
            }
        } else if (lights[i] == GREEN_LIGHT) {
            if (current_time % 5 == 0) {
                set_light(i, YELLOW_LIGHT);
            }
        } else if (lights[i] == YELLOW_LIGHT) {
            if (current_time % 5 == 0) {
                set_light(i, RED_LIGHT);
            }
        }
    }
}

void cross_pedestrians(int current_time) {
    if (current_time % 10 == 0) {
        for (int i = 0; i < NUM_LANES; i++) {
            if (lights[i] == PED_GREEN) {
                set_light(i, RED_LIGHT);
            }
        }
    }
}

void print_lights(int lights[]) {
    for (int i = 0; i < NUM_LANES; i++) {
        switch (lights[i]) {
            case RED_LIGHT:
                printf("R");
                break;
            case GREEN_LIGHT:
                printf("G");
                break;
            case YELLOW_LIGHT:
                printf("Y");
                break;
            case PED_GREEN:
                printf("P");
                break;
            default:
                printf("?");
                break;
        }
    }
}