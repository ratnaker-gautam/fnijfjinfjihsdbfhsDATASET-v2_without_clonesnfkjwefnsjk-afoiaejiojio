//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: configurable
#include <stdio.h>
#include <stdlib.h>

#define MAX_TRAFFIC_LIGHT_COUNT 5

typedef struct TrafficLight {
    int current_state;
    int next_state;
    int timer;
} TrafficLight;

TrafficLight traffic_lights[MAX_TRAFFIC_LIGHT_COUNT];

void simulate_traffic_flow() {
    for (int i = 0; i < MAX_TRAFFIC_LIGHT_COUNT; i++) {
        traffic_lights[i].timer++;

        switch (traffic_lights[i].current_state) {
            case 0:
                if (traffic_lights[i].timer % 3 == 0) {
                    traffic_lights[i].current_state = 1;
                    traffic_lights[i].next_state = 2;
                }
                break;
            case 1:
                if (traffic_lights[i].timer % 4 == 0) {
                    traffic_lights[i].current_state = 2;
                    traffic_lights[i].next_state = 0;
                }
                break;
            case 2:
                if (traffic_lights[i].timer % 5 == 0) {
                    traffic_lights[i].current_state = 0;
                    traffic_lights[i].next_state = 1;
                }
                break;
        }
    }
}

int main() {
    for (int i = 0; i < MAX_TRAFFIC_LIGHT_COUNT; i++) {
        traffic_lights[i].current_state = 0;
        traffic_lights[i].next_state = 1;
        traffic_lights[i].timer = 0;
    }

    simulate_traffic_flow();

    return 0;
}