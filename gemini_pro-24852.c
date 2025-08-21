//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <stdint.h>

#define NUM_INTERSECTIONS 4

typedef enum {
    STATE_RED,
    STATE_YELLOW,
    STATE_GREEN
} traffic_light_state_t;

typedef struct {
    traffic_light_state_t state;
    uint32_t time_remaining;
} traffic_light_t;

typedef struct {
    traffic_light_t lights[4];
} intersection_t;

void update_traffic_lights(intersection_t *intersection) {
    for (int i = 0; i < NUM_INTERSECTIONS; i++) {
        traffic_light_t *light = &intersection->lights[i];

        switch (light->state) {
            case STATE_RED:
                if (light->time_remaining == 0) {
                    light->state = STATE_YELLOW;
                    light->time_remaining = 5;
                } else {
                    light->time_remaining--;
                }
                break;
            case STATE_YELLOW:
                if (light->time_remaining == 0) {
                    light->state = STATE_GREEN;
                    light->time_remaining = 10;
                } else {
                    light->time_remaining--;
                }
                break;
            case STATE_GREEN:
                if (light->time_remaining == 0) {
                    light->state = STATE_RED;
                    light->time_remaining = 15;
                } else {
                    light->time_remaining--;
                }
                break;
        }
    }
}

void print_traffic_lights(intersection_t *intersection) {
    for (int i = 0; i < NUM_INTERSECTIONS; i++) {
        traffic_light_t *light = &intersection->lights[i];

        switch (light->state) {
            case STATE_RED:
                printf("Red");
                break;
            case STATE_YELLOW:
                printf("Yellow");
                break;
            case STATE_GREEN:
                printf("Green");
                break;
        }

        printf(" (%u)\n", light->time_remaining);
    }
}

int main() {
    intersection_t intersection;

    for (int i = 0; i < NUM_INTERSECTIONS; i++) {
        intersection.lights[i].state = STATE_RED;
        intersection.lights[i].time_remaining = 15;
    }

    while (true) {
        update_traffic_lights(&intersection);
        print_traffic_lights(&intersection);

        sleep(1);
    }

    return 0;
}