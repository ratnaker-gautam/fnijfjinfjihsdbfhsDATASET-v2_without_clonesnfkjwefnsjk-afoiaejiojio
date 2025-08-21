//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_LANES 4
#define RED_LIGHT_DURATION 10
#define GREEN_LIGHT_DURATION 20
#define YELLOW_LIGHT_DURATION 5

enum light_state {
    RED,
    GREEN,
    YELLOW
};

void initialize_lights(enum light_state *lights) {
    for (int i = 0; i < NUM_LANES; i++) {
        lights[i] = RED;
    }
}

void simulate_traffic(enum light_state *lights, int current_lane) {
    srand(time(NULL));
    int wait_time = rand() % (RED_LIGHT_DURATION + GREEN_LIGHT_DURATION + YELLOW_LIGHT_DURATION);

    if (wait_time < RED_LIGHT_DURATION) {
        printf("Lane %d is red\n", current_lane);
    } else if (wait_time < RED_LIGHT_DURATION + YELLOW_LIGHT_DURATION) {
        printf("Lane %d is yellow\n", current_lane);
    } else {
        printf("Lane %d is green\n", current_lane);
    }

    if (lights[current_lane] == RED) {
        lights[current_lane] = GREEN;
    } else if (lights[current_lane] == GREEN) {
        lights[current_lane] = YELLOW;
    } else {
        lights[current_lane] = RED;
    }
}

int main() {
    enum light_state lights[NUM_LANES];
    initialize_lights(lights);

    int current_lane = 0;

    while (1) {
        simulate_traffic(lights, current_lane);
        current_lane = (current_lane + 1) % NUM_LANES;
        usleep(1000000);
    }

    return 0;
}