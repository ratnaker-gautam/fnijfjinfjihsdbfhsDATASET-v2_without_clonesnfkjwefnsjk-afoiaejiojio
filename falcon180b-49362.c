//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 1
#define YELLOW_LIGHT 2
#define GREEN_LIGHT 3

#define RED_TIME 10
#define YELLOW_TIME 5
#define GREEN_TIME 15
#define TOTAL_TIME (RED_TIME + YELLOW_TIME + GREEN_TIME)

void traffic_light_controller(int light) {
    switch (light) {
        case RED_LIGHT:
            printf("Red light\n");
            break;
        case YELLOW_LIGHT:
            printf("Yellow light\n");
            break;
        case GREEN_LIGHT:
            printf("Green light\n");
            break;
        default:
            printf("Invalid light\n");
            break;
    }
}

int main() {
    int current_light = RED_LIGHT;
    int next_light = GREEN_LIGHT;
    int wait_time = RED_TIME;
    time_t start_time, end_time;

    printf("Traffic light controller started\n");

    time(&start_time);

    while (1) {
        if (current_light == RED_LIGHT) {
            printf("Current light: Red\n");
            traffic_light_controller(current_light);
        } else if (current_light == YELLOW_LIGHT) {
            printf("Current light: Yellow\n");
            traffic_light_controller(current_light);
        } else if (current_light == GREEN_LIGHT) {
            printf("Current light: Green\n");
            traffic_light_controller(current_light);
        }

        if (wait_time == 0) {
            printf("Switching to next light\n");
            if (next_light == RED_LIGHT) {
                current_light = RED_LIGHT;
                next_light = GREEN_LIGHT;
                wait_time = RED_TIME;
            } else if (next_light == YELLOW_LIGHT) {
                current_light = YELLOW_LIGHT;
                next_light = RED_LIGHT;
                wait_time = YELLOW_TIME;
            } else {
                current_light = GREEN_LIGHT;
                next_light = YELLOW_LIGHT;
                wait_time = GREEN_TIME;
            }
        } else {
            wait_time--;
        }

        time(&end_time);
        if (difftime(end_time, start_time) >= TOTAL_TIME) {
            printf("Traffic light cycle completed\n");
            exit(0);
        }
    }

    return 0;
}