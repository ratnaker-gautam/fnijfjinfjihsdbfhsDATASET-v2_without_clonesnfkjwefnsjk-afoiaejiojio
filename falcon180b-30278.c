//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT_DURATION 10
#define YELLOW_LIGHT_DURATION 3
#define GREEN_LIGHT_DURATION 20

#define NUM_LANES 4

void traffic_light_controller(int lane) {
    int red_light_duration = RED_LIGHT_DURATION;
    int yellow_light_duration = YELLOW_LIGHT_DURATION;
    int green_light_duration = GREEN_LIGHT_DURATION;

    printf("Traffic light controller for lane %d:\n", lane);

    while (1) {
        printf("Red light on for %d seconds...\n", red_light_duration);
        for (int i = 0; i < red_light_duration; i++) {
            printf("*");
        }
        printf("\n");

        printf("Yellow light on for %d seconds...\n", yellow_light_duration);
        for (int i = 0; i < yellow_light_duration; i++) {
            printf("*");
        }
        printf("\n");

        printf("Green light on for %d seconds...\n", green_light_duration);
        for (int i = 0; i < green_light_duration; i++) {
            printf("*");
        }
        printf("\n");

        printf("Repeat cycle for lane %d...\n", lane);
    }
}

int main() {
    srand(time(NULL));

    int num_lanes = NUM_LANES;

    for (int i = 0; i < num_lanes; i++) {
        traffic_light_controller(i);
    }

    return 0;
}