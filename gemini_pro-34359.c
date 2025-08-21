//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <unistd.h>

#define NUM_INTERSECTIONS 4

typedef enum {
    RED,
    YELLOW,
    GREEN
} traffic_light_state_t;

typedef struct {
    traffic_light_state_t state;
    uint32_t time_remaining;
} traffic_light_t;

typedef struct {
    traffic_light_t lights[NUM_INTERSECTIONS];
} traffic_light_controller_t;

traffic_light_controller_t controller;

void init_traffic_light_controller() {
    for (int i = 0; i < NUM_INTERSECTIONS; i++) {
        controller.lights[i].state = RED;
        controller.lights[i].time_remaining = 10;
    }
}

void update_traffic_light_controller() {
    for (int i = 0; i < NUM_INTERSECTIONS; i++) {
        if (controller.lights[i].time_remaining == 0) {
            switch (controller.lights[i].state) {
                case RED:
                    controller.lights[i].state = GREEN;
                    controller.lights[i].time_remaining = 10;
                    break;
                case YELLOW:
                    controller.lights[i].state = RED;
                    controller.lights[i].time_remaining = 10;
                    break;
                case GREEN:
                    controller.lights[i].state = YELLOW;
                    controller.lights[i].time_remaining = 5;
                    break;
            }
        } else {
            controller.lights[i].time_remaining--;
        }
    }
}

void display_traffic_light_controller() {
    for (int i = 0; i < NUM_INTERSECTIONS; i++) {
        switch (controller.lights[i].state) {
            case RED:
                printf("Intersection %d: RED\n", i);
                break;
            case YELLOW:
                printf("Intersection %d: YELLOW\n", i);
                break;
            case GREEN:
                printf("Intersection %d: GREEN\n", i);
                break;
        }
    }
}

int main() {
    init_traffic_light_controller();

    while (1) {
        update_traffic_light_controller();
        display_traffic_light_controller();
        sleep(1);
    }

    return 0;
}