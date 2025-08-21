//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 0
#define YELLOW_LIGHT 1
#define GREEN_LIGHT 2

#define RED_LIGHT_DURATION 10
#define YELLOW_LIGHT_DURATION 3
#define GREEN_LIGHT_DURATION 15

#define MAX_PEDESTRIAN_WAIT_TIME 15

int main() {
    int light_state = RED_LIGHT;
    int pedestrian_wait_time = 0;
    int light_duration = RED_LIGHT_DURATION;
    time_t start_time, end_time;

    srand(time(NULL));
    start_time = time(NULL);

    while (1) {
        switch (light_state) {
            case RED_LIGHT:
                printf("The light is red.\n");
                if (pedestrian_wait_time >= MAX_PEDESTRIAN_WAIT_TIME) {
                    light_state = GREEN_LIGHT;
                    pedestrian_wait_time = 0;
                } else {
                    pedestrian_wait_time++;
                }
                break;
            case YELLOW_LIGHT:
                printf("The light is yellow.\n");
                light_duration = YELLOW_LIGHT_DURATION;
                break;
            case GREEN_LIGHT:
                printf("The light is green.\n");
                if (light_duration == GREEN_LIGHT_DURATION) {
                    light_state = YELLOW_LIGHT;
                } else {
                    light_duration++;
                }
                break;
        }

        end_time = time(NULL);
        if (difftime(end_time, start_time) >= light_duration) {
            light_duration = 0;
            start_time = end_time;
        }

        sleep(1);
    }

    return 0;
}