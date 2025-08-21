//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 0
#define YELLOW_LIGHT 1
#define GREEN_LIGHT 2
#define PEDESTRIAN_LIGHT 3

#define LIGHT_CHANGE_INTERVAL 5 // in seconds
#define PEDESTRIAN_CROSSING_TIME 10 // in seconds
#define NUM_OF_LIGHTS 4

int main() {
    int lights[NUM_OF_LIGHTS];
    int current_light = 0;
    int light_change_interval_count = 0;
    int pedestrian_crossing_count = 0;

    srand(time(NULL));

    for (int i = 0; i < NUM_OF_LIGHTS; i++) {
        lights[i] = rand() % 3; // randomize initial light state
    }

    while (1) {
        system("clear");
        printf("Current light state:\n");
        for (int i = 0; i < NUM_OF_LIGHTS; i++) {
            printf("%d: ", i);
            if (lights[i] == RED_LIGHT) {
                printf("RED\n");
            } else if (lights[i] == YELLOW_LIGHT) {
                printf("YELLOW\n");
            } else if (lights[i] == GREEN_LIGHT) {
                printf("GREEN\n");
            } else if (lights[i] == PEDESTRIAN_LIGHT) {
                printf("PEDESTRIAN\n");
            }
        }

        if (light_change_interval_count == LIGHT_CHANGE_INTERVAL) {
            light_change_interval_count = 0;
            current_light++;
            if (current_light >= NUM_OF_LIGHTS) {
                current_light = 0;
            }
            lights[current_light] = rand() % 3; // randomize next light state
        }

        if (pedestrian_crossing_count == PEDESTRIAN_CROSSING_TIME) {
            pedestrian_crossing_count = 0;
            lights[current_light] = PEDESTRIAN_LIGHT;
        }

        light_change_interval_count++;
        pedestrian_crossing_count++;

        sleep(1);
    }

    return 0;
}