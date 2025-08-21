//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define RED 0
#define GREEN 1
#define YELLOW 2
#define PEDESTRIAN 3
#define NUM_LIGHTS 4

int main() {
    int light_state[NUM_LIGHTS] = {RED, RED, RED, RED};
    int current_light = 0;
    int light_duration[NUM_LIGHTS] = {10, 20, 30, 10};
    int pedestrian_duration = 10;
    int total_duration = 60;
    int time_elapsed = 0;
    int time_remaining = 0;
    int i;

    srand(time(NULL));

    for (i = 0; i < NUM_LIGHTS; i++) {
        light_duration[i] += rand() % 5;
    }

    while (time_elapsed < total_duration) {
        for (i = 0; i < NUM_LIGHTS; i++) {
            if (light_state[i] == GREEN && time_elapsed >= light_duration[i]) {
                light_state[i] = YELLOW;
            } else if (light_state[i] == YELLOW && time_elapsed >= light_duration[i] + pedestrian_duration) {
                light_state[i] = RED;
            } else if (light_state[i] == RED && time_elapsed >= light_duration[i] + pedestrian_duration) {
                light_state[i] = GREEN;
            }
        }

        current_light++;
        if (current_light >= NUM_LIGHTS) {
            current_light = 0;
        }

        light_state[current_light] = PEDESTRIAN;
        time_remaining = light_duration[current_light] + pedestrian_duration;

        printf("Light %d is now active for %d seconds.\n", current_light + 1, time_remaining);

        time_elapsed += time_remaining;
    }

    return 0;
}