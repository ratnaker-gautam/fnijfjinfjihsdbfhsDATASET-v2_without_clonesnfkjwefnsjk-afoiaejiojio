//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 0
#define YELLOW_LIGHT 1
#define GREEN_LIGHT 2

int main() {
    int light_state = RED_LIGHT;
    int current_time = 0;
    int cycle_time = 1000; // 1 second
    int red_time = 500; // 0.5 seconds
    int green_time = 300; // 0.3 seconds
    int yellow_time = 200; // 0.2 seconds

    srand(time(NULL));

    while (1) {
        current_time += 1;

        if (current_time >= cycle_time) {
            current_time = 0;

            if (light_state == RED_LIGHT) {
                printf("Red light\n");
            } else if (light_state == YELLOW_LIGHT) {
                printf("Yellow light\n");
            } else if (light_state == GREEN_LIGHT) {
                printf("Green light\n");
            }

            light_state = (light_state + 1) % 3;
        }

        if (light_state == RED_LIGHT) {
            if (current_time >= red_time) {
                printf("Red light\n");
            } else {
                printf("Red light, %d seconds remaining\n", red_time - current_time);
            }
        } else if (light_state == YELLOW_LIGHT) {
            if (current_time >= yellow_time) {
                printf("Yellow light\n");
            } else {
                printf("Yellow light, %d seconds remaining\n", yellow_time - current_time);
            }
        } else if (light_state == GREEN_LIGHT) {
            if (current_time >= green_time) {
                printf("Green light\n");
            } else {
                printf("Green light, %d seconds remaining\n", green_time - current_time);
            }
        }
    }

    return 0;
}