//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 0
#define YELLOW_LIGHT 1
#define GREEN_LIGHT 2

#define RED_LIGHT_TIME 5
#define YELLOW_LIGHT_TIME 3
#define GREEN_LIGHT_TIME 7

int main() {
    int light_state = RED_LIGHT;
    int light_time = RED_LIGHT_TIME;
    srand(time(NULL));

    while (1) {
        printf("Light state: %d\n", light_state);
        printf("Light time: %d\n", light_time);
        printf("---------------------------------\n");

        switch (light_state) {
            case RED_LIGHT:
                if (light_time == 0) {
                    light_state = GREEN_LIGHT;
                    light_time = GREEN_LIGHT_TIME;
                } else {
                    light_time--;
                }
                break;
            case YELLOW_LIGHT:
                if (light_time == 0) {
                    light_state = RED_LIGHT;
                    light_time = RED_LIGHT_TIME;
                } else {
                    light_time--;
                }
                break;
            case GREEN_LIGHT:
                if (light_time == 0) {
                    light_state = YELLOW_LIGHT;
                    light_time = YELLOW_LIGHT_TIME;
                } else {
                    light_time--;
                }
                break;
        }

        if (rand() % 2 == 0) {
            printf("Pedestrian crossing...\n");
        }

        if (rand() % 3 == 0) {
            printf("Car passing by...\n");
        }

        if (rand() % 5 == 0) {
            printf("Emergency vehicle approaching...\n");
        }

        if (light_state == GREEN_LIGHT && light_time == 0) {
            printf("Emergency! Stopping all traffic...\n");
            light_state = RED_LIGHT;
            light_time = RED_LIGHT_TIME;
        }

        if (light_state == RED_LIGHT && light_time == 0) {
            printf("Emergency over. Resuming normal operation...\n");
            light_state = GREEN_LIGHT;
            light_time = GREEN_LIGHT_TIME;
        }

        sleep(1);
    }

    return 0;
}