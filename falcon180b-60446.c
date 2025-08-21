//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the time intervals for each light phase
#define GREEN_TIME 15
#define YELLOW_TIME 3
#define RED_TIME 30

enum traffic_light_state {
    GREEN,
    YELLOW,
    RED
};

void switch_to_next_state(enum traffic_light_state* state) {
    switch (*state) {
        case GREEN:
            *state = YELLOW;
            break;
        case YELLOW:
            *state = RED;
            break;
        case RED:
            *state = GREEN;
            break;
    }
}

int main() {
    enum traffic_light_state state = GREEN;
    int green_time_left = GREEN_TIME;
    int yellow_time_left = YELLOW_TIME;
    int red_time_left = RED_TIME;

    printf("Traffic light starting...\n");

    while (1) {
        switch (state) {
            case GREEN:
                printf("Green light is on\n");
                green_time_left--;

                if (green_time_left == 0) {
                    switch_to_next_state(&state);
                }
                break;

            case YELLOW:
                printf("Yellow light is on\n");
                yellow_time_left--;

                if (yellow_time_left == 0) {
                    switch_to_next_state(&state);
                }
                break;

            case RED:
                printf("Red light is on\n");
                red_time_left--;

                if (red_time_left == 0) {
                    switch_to_next_state(&state);
                }
                break;
        }

        if (state == GREEN) {
            green_time_left = GREEN_TIME;
        } else if (state == YELLOW) {
            yellow_time_left = YELLOW_TIME;
        } else {
            red_time_left = RED_TIME;
        }

        if (state == RED) {
            printf("Pedestrians can cross now\n");
        }

        sleep(1);
    }

    return 0;
}