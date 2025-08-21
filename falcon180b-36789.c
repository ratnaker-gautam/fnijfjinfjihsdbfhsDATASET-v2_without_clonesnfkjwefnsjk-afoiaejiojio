//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 1
#define YELLOW_LIGHT 2
#define GREEN_LIGHT 3
#define PEDESTRIAN_LIGHT 4

#define RED_LIGHT_DURATION 10 // seconds
#define YELLOW_LIGHT_DURATION 3 // seconds
#define GREEN_LIGHT_DURATION 15 // seconds
#define PEDESTRIAN_LIGHT_DURATION 5 // seconds

void light_change(int current_light, int next_light, int duration) {
    printf("Light changing from %d to %d in %d seconds\n", current_light, next_light, duration);
    sleep(duration);
    printf("Light changed to %d\n", next_light);
}

void traffic_light_controller() {
    int current_light = RED_LIGHT;
    int next_light = GREEN_LIGHT;

    while (1) {
        light_change(current_light, next_light, get_light_duration(current_light));
        current_light = next_light;

        if (current_light == PEDESTRIAN_LIGHT) {
            next_light = RED_LIGHT;
        } else {
            next_light = (current_light + 1) % 4;
        }

        sleep(1);
    }
}

int get_light_duration(int light) {
    switch (light) {
        case RED_LIGHT:
            return RED_LIGHT_DURATION;
        case YELLOW_LIGHT:
            return YELLOW_LIGHT_DURATION;
        case GREEN_LIGHT:
            return GREEN_LIGHT_DURATION;
        case PEDESTRIAN_LIGHT:
            return PEDESTRIAN_LIGHT_DURATION;
        default:
            return 0;
    }
}

int main() {
    traffic_light_controller();
    return 0;
}