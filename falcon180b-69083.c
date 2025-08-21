//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED 1
#define YELLOW 2
#define GREEN 3
#define PEDESTRIAN_RED 4
#define PEDESTRIAN_GREEN 5
#define NUM_LIGHTS 6

int main() {
    int light_state[NUM_LIGHTS] = {RED, YELLOW, GREEN, PEDESTRIAN_RED, PEDESTRIAN_RED, PEDESTRIAN_RED};
    int current_light = 0;
    int pedestrian_request_count[NUM_LIGHTS] = {0, 0, 0, 0, 0, 0};
    int pedestrian_request_threshold = 3;
    int pedestrian_crossing_time = 10;
    int pedestrian_countdown = 0;

    srand(time(NULL));

    while (1) {
        printf("Current light: %d\n", current_light);
        printf("Pedestrian request count: ");
        for (int i = 0; i < NUM_LIGHTS; i++) {
            printf("%d ", pedestrian_request_count[i]);
        }
        printf("\n");

        if (light_state[current_light] == RED && pedestrian_request_count[current_light] >= pedestrian_request_threshold) {
            light_state[current_light] = PEDESTRIAN_RED;
            pedestrian_request_count[current_light] = 0;
            pedestrian_countdown = pedestrian_crossing_time;
        } else if (light_state[current_light] == PEDESTRIAN_RED) {
            if (pedestrian_countdown > 0) {
                printf("Pedestrian countdown: %d\n", pedestrian_countdown);
                pedestrian_countdown--;
            } else {
                light_state[current_light] = RED;
            }
        } else if (light_state[current_light] == GREEN && pedestrian_request_count[current_light] >= pedestrian_request_threshold) {
            light_state[current_light] = YELLOW;
            pedestrian_request_count[current_light] = 0;
        } else if (light_state[current_light] == YELLOW) {
            light_state[current_light] = RED;
        } else if (light_state[current_light] == GREEN) {
            if (rand() % 2 == 0) {
                light_state[current_light] = YELLOW;
            }
        }

        current_light = (current_light + 1) % NUM_LIGHTS;
    }

    return 0;
}