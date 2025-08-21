//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 0
#define YELLOW_LIGHT 1
#define GREEN_LIGHT 2
#define PEDESTRIAN_LIGHT 3

#define LIGHT_DURATION 10 // seconds

// Function to print the current state of the traffic lights
void print_lights(int lights[]) {
    for (int i = 0; i < 4; i++) {
        if (lights[i] == RED_LIGHT) {
            printf("Red light is on\n");
        } else if (lights[i] == YELLOW_LIGHT) {
            printf("Yellow light is on\n");
        } else if (lights[i] == GREEN_LIGHT) {
            printf("Green light is on\n");
        } else if (lights[i] == PEDESTRIAN_LIGHT) {
            printf("Pedestrian light is on\n");
        }
    }
}

// Function to change the state of the traffic lights
void change_lights(int lights[]) {
    for (int i = 0; i < 4; i++) {
        if (lights[i] == RED_LIGHT) {
            lights[i] = YELLOW_LIGHT;
        } else if (lights[i] == YELLOW_LIGHT) {
            lights[i] = GREEN_LIGHT;
        } else if (lights[i] == GREEN_LIGHT) {
            lights[i] = RED_LIGHT;
        } else if (lights[i] == PEDESTRIAN_LIGHT) {
            lights[i] = YELLOW_LIGHT;
        }
    }
}

// Function to simulate the traffic lights
void traffic_lights(int lights[]) {
    int current_light = RED_LIGHT;
    int pedestrian_light = PEDESTRIAN_LIGHT;

    while (1) {
        print_lights(lights);

        if (current_light == RED_LIGHT) {
            printf("Waiting for %d seconds...\n", LIGHT_DURATION);
            sleep(LIGHT_DURATION);
            change_lights(lights);
        } else if (current_light == YELLOW_LIGHT) {
            printf("Waiting for %d seconds...\n", LIGHT_DURATION);
            sleep(LIGHT_DURATION);
            change_lights(lights);
        } else if (current_light == GREEN_LIGHT) {
            printf("Waiting for %d seconds...\n", LIGHT_DURATION);
            sleep(LIGHT_DURATION);
            change_lights(lights);
        } else if (current_light == PEDESTRIAN_LIGHT) {
            printf("Waiting for %d seconds...\n", LIGHT_DURATION);
            sleep(LIGHT_DURATION);
            change_lights(lights);
        }
    }
}

int main() {
    int lights[4] = {RED_LIGHT, RED_LIGHT, RED_LIGHT, RED_LIGHT};
    traffic_lights(lights);

    return 0;
}