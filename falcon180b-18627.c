//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 0
#define YELLOW_LIGHT 1
#define GREEN_LIGHT 2

void traffic_light_controller(int* current_light, int* next_light) {
    int duration_red = 30;
    int duration_yellow = 3;
    int duration_green = 27;

    switch(*current_light) {
        case RED_LIGHT:
            *next_light = YELLOW_LIGHT;
            printf("Current light is red, next light will be yellow.\n");
            break;
        case YELLOW_LIGHT:
            *next_light = GREEN_LIGHT;
            printf("Current light is yellow, next light will be green.\n");
            break;
        case GREEN_LIGHT:
            *next_light = RED_LIGHT;
            printf("Current light is green, next light will be red.\n");
            break;
    }

    // Simulate the duration of the current light
    switch(*current_light) {
        case RED_LIGHT:
            printf("Current light is red, waiting for %d seconds...\n", duration_red);
            fflush(stdout);
            sleep(duration_red);
            break;
        case YELLOW_LIGHT:
            printf("Current light is yellow, waiting for %d seconds...\n", duration_yellow);
            fflush(stdout);
            sleep(duration_yellow);
            break;
        case GREEN_LIGHT:
            printf("Current light is green, waiting for %d seconds...\n", duration_green);
            fflush(stdout);
            sleep(duration_green);
            break;
    }
}

int main() {
    int current_light = RED_LIGHT;
    int next_light = RED_LIGHT;

    while(1) {
        traffic_light_controller(&current_light, &next_light);
        current_light = next_light;
    }

    return 0;
}