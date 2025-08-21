//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 0
#define YELLOW_LIGHT 1
#define GREEN_LIGHT 2

#define LIGHT_CHANGE_INTERVAL 5 // in seconds

int main() {
    srand(time(NULL));
    int light_state = RED_LIGHT;
    int pedestrians_count = 0;
    int vehicles_count = 0;

    while (1) {
        printf("Current state of the traffic light: ");
        switch (light_state) {
            case RED_LIGHT:
                printf("red\n");
                break;
            case YELLOW_LIGHT:
                printf("yellow\n");
                break;
            case GREEN_LIGHT:
                printf("green\n");
                break;
            default:
                printf("unknown\n");
        }

        if (light_state == RED_LIGHT) {
            pedestrians_count = rand() % 5 + 1;
            printf("Number of pedestrians waiting to cross: %d\n", pedestrians_count);
        } else if (light_state == GREEN_LIGHT) {
            vehicles_count = rand() % 10 + 1;
            printf("Number of vehicles passing through: %d\n", vehicles_count);
        }

        if (light_state == RED_LIGHT) {
            light_state = GREEN_LIGHT;
        } else if (light_state == GREEN_LIGHT) {
            light_state = YELLOW_LIGHT;
        } else if (light_state == YELLOW_LIGHT) {
            light_state = RED_LIGHT;
        }

        printf("\n");
        sleep(LIGHT_CHANGE_INTERVAL);
    }

    return 0;
}