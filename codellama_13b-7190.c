//Code Llama-13B DATASET v1.0 Category: Traffic Light Controller ; Style: interoperable
// traffic_light_controller.c

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define NUM_LIGHTS 3

enum light_states {
    RED,
    YELLOW,
    GREEN
};

typedef struct {
    int light_state;
    int time_elapsed;
} traffic_light_t;

void traffic_light_init(traffic_light_t* lights) {
    for (int i = 0; i < NUM_LIGHTS; i++) {
        lights[i].light_state = RED;
        lights[i].time_elapsed = 0;
    }
}

void traffic_light_update(traffic_light_t* lights) {
    for (int i = 0; i < NUM_LIGHTS; i++) {
        if (lights[i].light_state == RED) {
            lights[i].time_elapsed += 1;
            if (lights[i].time_elapsed == 5) {
                lights[i].light_state = GREEN;
                lights[i].time_elapsed = 0;
            }
        } else if (lights[i].light_state == GREEN) {
            lights[i].time_elapsed += 1;
            if (lights[i].time_elapsed == 10) {
                lights[i].light_state = YELLOW;
                lights[i].time_elapsed = 0;
            }
        } else if (lights[i].light_state == YELLOW) {
            lights[i].time_elapsed += 1;
            if (lights[i].time_elapsed == 3) {
                lights[i].light_state = RED;
                lights[i].time_elapsed = 0;
            }
        }
    }
}

void traffic_light_print(traffic_light_t* lights) {
    for (int i = 0; i < NUM_LIGHTS; i++) {
        if (lights[i].light_state == RED) {
            printf("Red\n");
        } else if (lights[i].light_state == YELLOW) {
            printf("Yellow\n");
        } else if (lights[i].light_state == GREEN) {
            printf("Green\n");
        }
    }
}

int main() {
    traffic_light_t lights[NUM_LIGHTS];
    traffic_light_init(lights);

    while (1) {
        traffic_light_update(lights);
        traffic_light_print(lights);
        sleep(1);
    }

    return 0;
}