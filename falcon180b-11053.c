//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define RED_LIGHT 1
#define YELLOW_LIGHT 2
#define GREEN_LIGHT 3

#define RED_LIGHT_DURATION 10
#define YELLOW_LIGHT_DURATION 3
#define GREEN_LIGHT_DURATION 15

void light_change(int current_light, int next_light) {
    printf("Light changing from %d to %d\n", current_light, next_light);
    usleep(500000);
}

void traffic_light_controller() {
    int current_light = RED_LIGHT;
    int next_light = GREEN_LIGHT;

    while (1) {
        if (current_light == RED_LIGHT) {
            printf("Current light: RED\n");
            light_change(current_light, next_light);
            current_light = next_light;
            next_light = YELLOW_LIGHT;
        } else if (current_light == YELLOW_LIGHT) {
            printf("Current light: YELLOW\n");
            light_change(current_light, next_light);
            current_light = next_light;
            next_light = RED_LIGHT;
        } else if (current_light == GREEN_LIGHT) {
            printf("Current light: GREEN\n");
            light_change(current_light, next_light);
            current_light = next_light;
            next_light = YELLOW_LIGHT;
        }

        usleep(RED_LIGHT_DURATION * 1000000);
        usleep(YELLOW_LIGHT_DURATION * 1000000);
        usleep(GREEN_LIGHT_DURATION * 1000000);
    }
}

int main() {
    traffic_light_controller();
    return 0;
}