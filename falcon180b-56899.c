//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 0
#define YELLOW_LIGHT 1
#define GREEN_LIGHT 2

#define LIGHT_RED "RED"
#define LIGHT_YELLOW "YELLOW"
#define LIGHT_GREEN "GREEN"

#define LIGHT_DURATION 5 // In seconds
#define RED_TO_GREEN_DURATION 30 // In seconds
#define GREEN_TO_RED_DURATION 30 // In seconds
#define RED_TO_YELLOW_DURATION 5 // In seconds
#define YELLOW_TO_RED_DURATION 5 // In seconds
#define YELLOW_TO_GREEN_DURATION 5 // In seconds

void light_change(int* current_light, int* duration) {
    switch(*current_light) {
        case RED_LIGHT:
            *duration = RED_TO_GREEN_DURATION;
            *current_light = GREEN_LIGHT;
            break;
        case YELLOW_LIGHT:
            *duration = YELLOW_TO_RED_DURATION;
            *current_light = RED_LIGHT;
            break;
        case GREEN_LIGHT:
            *duration = GREEN_TO_RED_DURATION;
            *current_light = YELLOW_LIGHT;
            break;
        default:
            break;
    }
}

void handle_light_change(int current_light, int duration) {
    printf("Light changed from %s to %s for %d seconds\n", LIGHT_RED, LIGHT_GREEN, duration);
    sleep(duration);
    printf("Light changed from %s to %s for %d seconds\n", LIGHT_GREEN, LIGHT_RED, duration);
}

int main() {
    int current_light = RED_LIGHT;
    int duration = LIGHT_DURATION;

    while(1) {
        light_change(&current_light, &duration);
        handle_light_change(current_light, duration);
    }

    return 0;
}