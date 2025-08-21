//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: realistic
#include <stdio.h>
#include <time.h>
#include <stdlib.h>

#define RED_LIGHT 1
#define YELLOW_LIGHT 2
#define GREEN_LIGHT 3

#define RED_LIGHT_DURATION 5
#define YELLOW_LIGHT_DURATION 3
#define GREEN_LIGHT_DURATION 7

void traffic_light_controller() {
    int current_light = RED_LIGHT;
    time_t start_time = time(NULL);

    while (1) {
        time_t current_time = time(NULL);
        int elapsed_seconds = difftime(current_time, start_time);

        if (elapsed_seconds >= RED_LIGHT_DURATION) {
            current_light = YELLOW_LIGHT;
            start_time = current_time;
        } else if (elapsed_seconds >= RED_LIGHT_DURATION + YELLOW_LIGHT_DURATION) {
            current_light = GREEN_LIGHT;
            start_time = current_time;
        } else if (elapsed_seconds >= RED_LIGHT_DURATION + YELLOW_LIGHT_DURATION + GREEN_LIGHT_DURATION) {
            current_light = RED_LIGHT;
            start_time = current_time;
        }

        switch (current_light) {
            case RED_LIGHT:
                printf("Traffic light is red.\n");
                break;
            case YELLOW_LIGHT:
                printf("Traffic light is yellow.\n");
                break;
            case GREEN_LIGHT:
                printf("Traffic light is green.\n");
                break;
            default:
                printf("Invalid traffic light state.\n");
        }

        sleep(1);
    }
}

int main() {
    traffic_light_controller();
    return 0;
}