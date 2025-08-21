//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED 0
#define YELLOW 1
#define GREEN 2

#define LENGTH_RED 10
#define LENGTH_YELLOW 5
#define LENGTH_GREEN 15

void light_control(int *light_state, int *red_time, int *yellow_time, int *green_time) {
    int next_state = *light_state;
    int next_red_time = *red_time;
    int next_yellow_time = *yellow_time;
    int next_green_time = *green_time;

    if (next_state == RED) {
        next_red_time--;
        if (next_red_time == 0) {
            next_state = YELLOW;
            next_red_time = LENGTH_RED;
            next_yellow_time = LENGTH_YELLOW;
            next_green_time = LENGTH_GREEN;
        }
    } else if (next_state == YELLOW) {
        next_yellow_time--;
        if (next_yellow_time == 0) {
            next_state = GREEN;
            next_yellow_time = LENGTH_YELLOW;
            next_green_time = LENGTH_GREEN;
        }
    } else if (next_state == GREEN) {
        next_green_time--;
        if (next_green_time == 0) {
            next_state = RED;
            next_red_time = LENGTH_RED;
            next_yellow_time = LENGTH_YELLOW;
        }
    }

    *light_state = next_state;
    *red_time = next_red_time;
    *yellow_time = next_yellow_time;
    *green_time = next_green_time;
}

int main() {
    int light_state = RED;
    int red_time = LENGTH_RED;
    int yellow_time = LENGTH_YELLOW;
    int green_time = LENGTH_GREEN;

    while (1) {
        light_control(&light_state, &red_time, &yellow_time, &green_time);

        if (light_state == RED) {
            printf("Traffic light is RED\n");
        } else if (light_state == YELLOW) {
            printf("Traffic light is YELLOW\n");
        } else if (light_state == GREEN) {
            printf("Traffic light is GREEN\n");
        }

        sleep(1);
    }

    return 0;
}