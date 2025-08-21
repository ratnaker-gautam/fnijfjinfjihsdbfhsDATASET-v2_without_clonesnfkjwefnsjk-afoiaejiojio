//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 0
#define YELLOW_LIGHT 1
#define GREEN_LIGHT 2

#define RED_LIGHT_DURATION 5 // seconds
#define YELLOW_LIGHT_DURATION 3 // seconds
#define GREEN_LIGHT_DURATION 7 // seconds
#define TOTAL_CYCLE_DURATION (RED_LIGHT_DURATION + YELLOW_LIGHT_DURATION + GREEN_LIGHT_DURATION)

void traffic_light_controller(int* current_light, int* current_duration, int* current_total_duration) {
    switch(*current_light) {
        case RED_LIGHT:
            printf("The traffic light is red.\n");
            *current_duration += 1;
            if (*current_duration == RED_LIGHT_DURATION) {
                *current_light = YELLOW_LIGHT;
                *current_duration = 0;
            }
            break;
        case YELLOW_LIGHT:
            printf("The traffic light is yellow.\n");
            *current_duration += 1;
            if (*current_duration == YELLOW_LIGHT_DURATION) {
                *current_light = GREEN_LIGHT;
                *current_duration = 0;
            }
            break;
        case GREEN_LIGHT:
            printf("The traffic light is green.\n");
            *current_duration += 1;
            if (*current_duration == GREEN_LIGHT_DURATION) {
                *current_light = RED_LIGHT;
                *current_duration = 0;
            }
            break;
    }
    *current_total_duration += 1;
    if (*current_total_duration == TOTAL_CYCLE_DURATION) {
        *current_total_duration = 0;
    }
}

int main() {
    int current_light = RED_LIGHT;
    int current_duration = 0;
    int current_total_duration = 0;

    while (1) {
        traffic_light_controller(&current_light, &current_duration, &current_total_duration);
        if (current_total_duration == TOTAL_CYCLE_DURATION) {
            printf("One cycle completed.\n");
        }
        sleep(1);
    }

    return 0;
}