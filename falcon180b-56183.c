//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT_DURATION 10
#define YELLOW_LIGHT_DURATION 5
#define GREEN_LIGHT_DURATION 15
#define TOTAL_CYCLE_DURATION (RED_LIGHT_DURATION + YELLOW_LIGHT_DURATION + GREEN_LIGHT_DURATION)

#define NUM_LANES 4

enum light_state {
    RED_LIGHT,
    YELLOW_LIGHT,
    GREEN_LIGHT
};

void traffic_light_controller(int lane) {
    enum light_state current_state = RED_LIGHT;
    int light_duration_countdown = RED_LIGHT_DURATION;

    while (1) {
        printf("Lane %d: ", lane);

        switch (current_state) {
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
                printf("Invalid light state\n");
                break;
        }

        if (light_duration_countdown <= 0) {
            light_duration_countdown = TOTAL_CYCLE_DURATION;

            switch (current_state) {
                case RED_LIGHT:
                    current_state = GREEN_LIGHT;
                    break;
                case YELLOW_LIGHT:
                    current_state = RED_LIGHT;
                    break;
                case GREEN_LIGHT:
                    current_state = YELLOW_LIGHT;
                    break;
            }
        } else {
            light_duration_countdown--;
        }

        sleep(1);
    }
}

int main() {
    int i;

    for (i = 1; i <= NUM_LANES; i++) {
        printf("Starting traffic light controller for lane %d...\n", i);
        traffic_light_controller(i);
    }

    return 0;
}