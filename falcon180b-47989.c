//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GREEN_LIGHT 1
#define YELLOW_LIGHT 2
#define RED_LIGHT 3

#define MAX_CYCLE_TIME 100 // in seconds
#define GREEN_LIGHT_DURATION 30 // in seconds
#define YELLOW_LIGHT_DURATION 3 // in seconds
#define RED_LIGHT_DURATION 30 // in seconds

int main() {
    int current_light = GREEN_LIGHT;
    int cycle_time = MAX_CYCLE_TIME;
    int green_light_duration = GREEN_LIGHT_DURATION;
    int yellow_light_duration = YELLOW_LIGHT_DURATION;
    int red_light_duration = RED_LIGHT_DURATION;

    printf("Traffic light controller started.\n");

    while (1) {
        switch (current_light) {
            case GREEN_LIGHT:
                printf("Green light on.\n");
                fflush(stdout);
                sleep(green_light_duration);
                current_light = YELLOW_LIGHT;
                green_light_duration = rand() % 5 + 1; // randomize duration
                cycle_time = rand() % (MAX_CYCLE_TIME - 10) + 10; // randomize cycle time
                break;
            case YELLOW_LIGHT:
                printf("Yellow light on.\n");
                fflush(stdout);
                sleep(yellow_light_duration);
                current_light = RED_LIGHT;
                cycle_time = rand() % (MAX_CYCLE_TIME - 10) + 10; // randomize cycle time
                break;
            case RED_LIGHT:
                printf("Red light on.\n");
                fflush(stdout);
                sleep(red_light_duration);
                current_light = GREEN_LIGHT;
                cycle_time = rand() % (MAX_CYCLE_TIME - 10) + 10; // randomize cycle time
                break;
            default:
                printf("Invalid light state.\n");
                exit(1);
        }

        printf("Cycle complete.\n");
        fflush(stdout);
        sleep(cycle_time);
    }

    return 0;
}