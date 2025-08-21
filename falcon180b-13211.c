//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define RED_LIGHT_DURATION 10
#define YELLOW_LIGHT_DURATION 5
#define GREEN_LIGHT_DURATION 15
#define TOTAL_CYCLE_DURATION (RED_LIGHT_DURATION + YELLOW_LIGHT_DURATION + GREEN_LIGHT_DURATION)

enum TrafficLight {
    RED_LIGHT,
    YELLOW_LIGHT,
    GREEN_LIGHT
};

void traffic_light_controller(void) {
    srand(time(NULL));
    int current_light = RED_LIGHT;
    int current_duration = 0;

    while (1) {
        printf("Current light: %s\n", current_light == RED_LIGHT? "Red" :
                current_light == YELLOW_LIGHT? "Yellow" : "Green");
        fflush(stdout);

        if (current_duration >= TOTAL_CYCLE_DURATION) {
            current_duration = 0;
            current_light = (enum TrafficLight) rand() % 3;
        }

        switch (current_light) {
            case RED_LIGHT:
                printf("Stopping...\n");
                fflush(stdout);
                break;
            case YELLOW_LIGHT:
                printf("Slowing down...\n");
                fflush(stdout);
                break;
            case GREEN_LIGHT:
                printf("Go! Go! Go!\n");
                fflush(stdout);
                break;
        }

        current_duration += 1;
        sleep(1);
    }

    return 0;
}

int main(void) {
    traffic_light_controller();
    return 0;
}