//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 0
#define YELLOW_LIGHT 1
#define GREEN_LIGHT 2

#define NUM_ROADS 4
#define NUM_LIGHTS 3

int light_states[NUM_LIGHTS];
int road_states[NUM_ROADS];

void initialize_lights() {
    for (int i = 0; i < NUM_LIGHTS; i++) {
        light_states[i] = RED_LIGHT;
    }
}

void initialize_roads() {
    for (int i = 0; i < NUM_ROADS; i++) {
        road_states[i] = 0;
    }
}

void change_light(int light_num) {
    if (light_states[light_num] == RED_LIGHT) {
        light_states[light_num] = GREEN_LIGHT;
    } else if (light_states[light_num] == GREEN_LIGHT) {
        light_states[light_num] = YELLOW_LIGHT;
    } else {
        light_states[light_num] = RED_LIGHT;
    }
}

void change_road(int road_num) {
    road_states[road_num] =!road_states[road_num];
}

void main() {
    srand(time(NULL));
    initialize_lights();
    initialize_roads();

    while (1) {
        for (int i = 0; i < NUM_LIGHTS; i++) {
            change_light(i);
        }

        for (int i = 0; i < NUM_ROADS; i++) {
            if (road_states[i]) {
                printf("Cars are moving on road %d\n", i + 1);
            } else {
                printf("Cars have stopped on road %d\n", i + 1);
            }
        }

        sleep(1);
    }
}