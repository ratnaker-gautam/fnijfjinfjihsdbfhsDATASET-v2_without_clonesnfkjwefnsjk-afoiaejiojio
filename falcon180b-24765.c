//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_LANES 4
#define RED_TIME 10
#define GREEN_TIME 20
#define YELLOW_TIME 5

enum light_state {
    RED = 0,
    YELLOW = 1,
    GREEN = 2,
};

void init_traffic_lights(enum light_state *lights, int num_lanes) {
    for (int i = 0; i < num_lanes; i++) {
        lights[i] = RED;
    }
}

void update_traffic_lights(enum light_state *lights, int num_lanes) {
    for (int i = 0; i < num_lanes; i++) {
        switch (lights[i]) {
            case RED:
                lights[i] = YELLOW;
                break;
            case YELLOW:
                lights[i] = GREEN;
                break;
            case GREEN:
                lights[i] = RED;
                break;
        }
    }
}

void print_traffic_lights(enum light_state *lights, int num_lanes) {
    for (int i = 0; i < num_lanes; i++) {
        printf("%s ", lights[i] == RED? "R" : lights[i] == YELLOW? "Y" : "G");
    }
    printf("\n");
}

int main() {
    enum light_state lights[NUM_LANES];
    init_traffic_lights(lights, NUM_LANES);

    while (1) {
        update_traffic_lights(lights, NUM_LANES);
        print_traffic_lights(lights, NUM_LANES);
        sleep(GREEN_TIME + YELLOW_TIME + RED_TIME);
    }

    return 0;
}