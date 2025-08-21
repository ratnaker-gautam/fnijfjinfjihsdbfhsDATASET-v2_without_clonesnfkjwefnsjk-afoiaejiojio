//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT_DURATION 10 // seconds
#define YELLOW_LIGHT_DURATION 3 // seconds
#define GREEN_LIGHT_DURATION 20 // seconds
#define TOTAL_CYCLE_DURATION (RED_LIGHT_DURATION + YELLOW_LIGHT_DURATION + GREEN_LIGHT_DURATION)

enum traffic_light_state {
    RED_LIGHT,
    YELLOW_LIGHT,
    GREEN_LIGHT
};

void traffic_light_controller(void) {
    enum traffic_light_state current_state = RED_LIGHT;
    time_t start_time = time(NULL);

    while (1) {
        time_t current_time = time(NULL);
        int elapsed_seconds = difftime(current_time, start_time);

        if (elapsed_seconds >= TOTAL_CYCLE_DURATION) {
            start_time = current_time;
        }

        switch (current_state) {
            case RED_LIGHT:
                if (elapsed_seconds >= RED_LIGHT_DURATION) {
                    current_state = YELLOW_LIGHT;
                }
                break;
            case YELLOW_LIGHT:
                if (elapsed_seconds >= YELLOW_LIGHT_DURATION) {
                    current_state = GREEN_LIGHT;
                }
                break;
            case GREEN_LIGHT:
                if (elapsed_seconds >= GREEN_LIGHT_DURATION) {
                    current_state = RED_LIGHT;
                }
                break;
        }

        printf("Current traffic light state: ");
        switch (current_state) {
            case RED_LIGHT:
                printf("red\n");
                break;
            case YELLOW_LIGHT:
                printf("yellow\n");
                break;
            case GREEN_LIGHT:
                printf("green\n");
                break;
        }

        sleep(1);
    }
}

int main(void) {
    traffic_light_controller();
    return 0;
}