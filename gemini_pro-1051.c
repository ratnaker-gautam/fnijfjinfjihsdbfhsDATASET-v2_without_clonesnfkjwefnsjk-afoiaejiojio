//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define GREEN 1
#define YELLOW 2
#define RED 3

#define NORTH_SOUTH 0
#define EAST_WEST 1

struct TrafficLight {
    int state;
    int direction;
    int time_remaining;
};

struct TrafficLightController {
    struct TrafficLight lights[2];
};

void init_traffic_light_controller(struct TrafficLightController *controller) {
    controller->lights[NORTH_SOUTH].state = GREEN;
    controller->lights[NORTH_SOUTH].direction = NORTH_SOUTH;
    controller->lights[NORTH_SOUTH].time_remaining = 10;

    controller->lights[EAST_WEST].state = RED;
    controller->lights[EAST_WEST].direction = EAST_WEST;
    controller->lights[EAST_WEST].time_remaining = 0;
}

void update_traffic_light_controller(struct TrafficLightController *controller) {
    for (int i = 0; i < 2; i++) {
        if (controller->lights[i].time_remaining > 0) {
            controller->lights[i].time_remaining--;
        } else {
            switch (controller->lights[i].state) {
                case GREEN:
                    controller->lights[i].state = YELLOW;
                    controller->lights[i].time_remaining = 5;
                    break;
                case YELLOW:
                    controller->lights[i].state = RED;
                    controller->lights[i].time_remaining = 10;
                    break;
                case RED:
                    controller->lights[i].state = GREEN;
                    controller->lights[i].time_remaining = 10;
                    break;
            }
        }
    }
}

void print_traffic_light_controller(struct TrafficLightController *controller) {
    printf("Traffic Light Controller:\n");
    for (int i = 0; i < 2; i++) {
        printf("  Light %d:\n", i + 1);
        printf("    State: %s\n", controller->lights[i].state == GREEN ? "GREEN" : controller->lights[i].state == YELLOW ? "YELLOW" : "RED");
        printf("    Direction: %s\n", controller->lights[i].direction == NORTH_SOUTH ? "NORTH-SOUTH" : "EAST-WEST");
        printf("    Time Remaining: %d\n", controller->lights[i].time_remaining);
    }
}

int main() {
    struct TrafficLightController controller;
    init_traffic_light_controller(&controller);

    while (true) {
        update_traffic_light_controller(&controller);
        print_traffic_light_controller(&controller);
        sleep(1);
    }

    return 0;
}