//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 1
#define YELLOW_LIGHT 2
#define GREEN_LIGHT 3
#define PEDESTRIAN_LIGHT 4
#define NUM_LIGHTS 5

int main() {
    int lights[NUM_LIGHTS];
    int current_light = 0;
    int light_duration = 5;  // in seconds
    int pedestrian_duration = 30;  // in seconds
    time_t start_time;
    time_t end_time;
    int i;

    // Initialize lights to off
    for (i = 0; i < NUM_LIGHTS; i++) {
        lights[i] = 0;
    }

    // Start the traffic light cycle
    start_time = time(NULL);
    while (1) {
        end_time = time(NULL);
        if (difftime(end_time, start_time) >= light_duration) {
            change_light(lights, current_light, current_light + 1);
            current_light = (current_light + 1) % NUM_LIGHTS;
            start_time = end_time;
        }

        // Check if pedestrian button has been pressed
        if (check_pedestrian_button()) {
            lights[PEDESTRIAN_LIGHT] = 1;
            start_time = end_time;
            while (difftime(end_time, start_time) < pedestrian_duration) {
                end_time = time(NULL);
            }
            lights[PEDESTRIAN_LIGHT] = 0;
        }

        for (i = 0; i < NUM_LIGHTS; i++) {
            printf("%d ", lights[i]);
        }
        printf("\n");
        fflush(stdout);
    }

    return 0;
}

void change_light(int lights[], int current_light, int new_light) {
    lights[current_light] = 0;
    lights[new_light] = 1;
}

int check_pedestrian_button() {
    // Simulate a pedestrian button press
    return 1;
}