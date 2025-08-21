//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED 0
#define YELLOW 1
#define GREEN 2

#define RED_LIGHT_DURATION 10 // Seconds
#define YELLOW_LIGHT_DURATION 3 // Seconds
#define GREEN_LIGHT_DURATION 20 // Seconds
#define TOTAL_LIGHT_DURATION (RED_LIGHT_DURATION + YELLOW_LIGHT_DURATION + GREEN_LIGHT_DURATION)

int main() {
    int current_light = RED;
    int light_duration = RED_LIGHT_DURATION;
    int total_lights = 0;

    srand(time(NULL));

    while (1) {
        printf("Current Traffic Light: ");
        if (current_light == RED) {
            printf("Red\n");
        } else if (current_light == YELLOW) {
            printf("Yellow\n");
        } else if (current_light == GREEN) {
            printf("Green\n");
        }

        total_lights++;

        if (total_lights == TOTAL_LIGHT_DURATION) {
            total_lights = 0;
        }

        if (current_light == RED) {
            if (light_duration == 0) {
                current_light = GREEN;
                light_duration = GREEN_LIGHT_DURATION;
            } else {
                light_duration--;
            }
        } else if (current_light == YELLOW) {
            if (light_duration == 0) {
                current_light = RED;
                light_duration = RED_LIGHT_DURATION;
            } else {
                light_duration--;
            }
        } else if (current_light == GREEN) {
            if (light_duration == 0) {
                current_light = YELLOW;
                light_duration = YELLOW_LIGHT_DURATION;
            } else {
                light_duration--;
            }
        }

        sleep(1);
    }

    return 0;
}