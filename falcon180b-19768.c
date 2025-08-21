//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 1
#define YELLOW_LIGHT 2
#define GREEN_LIGHT 3
#define PEDESTRIAN_LIGHT 4
#define NUM_LIGHTS 5

#define RED_LIGHT_DURATION 10
#define YELLOW_LIGHT_DURATION 3
#define GREEN_LIGHT_DURATION 15
#define PEDESTRIAN_LIGHT_DURATION 5
#define TOTAL_CYCLE_DURATION (RED_LIGHT_DURATION + YELLOW_LIGHT_DURATION + GREEN_LIGHT_DURATION + PEDESTRIAN_LIGHT_DURATION)

int main() {
    int light_state = RED_LIGHT;
    int pedestrian_light_state = PEDESTRIAN_LIGHT;
    time_t start_time, end_time;

    start_time = time(NULL);

    while (1) {
        switch (light_state) {
            case RED_LIGHT:
                printf("Red light is on for %d seconds...\n", RED_LIGHT_DURATION);
                fflush(stdout);
                sleep(RED_LIGHT_DURATION);
                light_state = YELLOW_LIGHT;
                break;
            case YELLOW_LIGHT:
                printf("Yellow light is on for %d seconds...\n", YELLOW_LIGHT_DURATION);
                fflush(stdout);
                sleep(YELLOW_LIGHT_DURATION);
                light_state = GREEN_LIGHT;
                break;
            case GREEN_LIGHT:
                printf("Green light is on for %d seconds...\n", GREEN_LIGHT_DURATION);
                fflush(stdout);
                sleep(GREEN_LIGHT_DURATION);
                light_state = RED_LIGHT;
                break;
            default:
                printf("Invalid light state\n");
                exit(1);
        }

        switch (pedestrian_light_state) {
            case PEDESTRIAN_LIGHT:
                printf("Pedestrian light is on for %d seconds...\n", PEDESTRIAN_LIGHT_DURATION);
                fflush(stdout);
                sleep(PEDESTRIAN_LIGHT_DURATION);
                pedestrian_light_state = GREEN_LIGHT;
                break;
            case GREEN_LIGHT:
                printf("Pedestrian light is off for %d seconds...\n", GREEN_LIGHT_DURATION);
                fflush(stdout);
                sleep(GREEN_LIGHT_DURATION);
                pedestrian_light_state = PEDESTRIAN_LIGHT;
                break;
            default:
                printf("Invalid pedestrian light state\n");
                exit(1);
        }
    }

    return 0;
}