//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 0
#define YELLOW_LIGHT 1
#define GREEN_LIGHT 2

#define RED_LIGHT_DURATION 10
#define YELLOW_LIGHT_DURATION 5
#define GREEN_LIGHT_DURATION 15

void traffic_light_controller(int* current_light, int* duration) {
    int next_light;
    int next_duration;
    srand(time(NULL));
    if (*current_light == RED_LIGHT) {
        next_light = YELLOW_LIGHT;
        next_duration = RED_LIGHT_DURATION + YELLOW_LIGHT_DURATION;
    } else if (*current_light == YELLOW_LIGHT) {
        next_light = GREEN_LIGHT;
        next_duration = YELLOW_LIGHT_DURATION + GREEN_LIGHT_DURATION;
    } else {
        next_light = RED_LIGHT;
        next_duration = GREEN_LIGHT_DURATION + RED_LIGHT_DURATION;
    }
    *current_light = next_light;
    *duration = next_duration;
}

int main() {
    int current_light = RED_LIGHT;
    int duration = RED_LIGHT_DURATION;
    while (1) {
        traffic_light_controller(&current_light, &duration);
        switch (current_light) {
            case RED_LIGHT:
                printf("Red light on for %d seconds\n", duration);
                break;
            case YELLOW_LIGHT:
                printf("Yellow light on for %d seconds\n", duration);
                break;
            case GREEN_LIGHT:
                printf("Green light on for %d seconds\n", duration);
                break;
            default:
                printf("Invalid traffic light\n");
        }
        sleep(duration);
    }
    return 0;
}