//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 0
#define YELLOW_LIGHT 1
#define GREEN_LIGHT 2

#define LIGHT_CHANGE_INTERVAL 5 // in seconds
#define TOTAL_LIGHTS 3

int main() {
    int current_light = RED_LIGHT;
    int light_change_count = 0;
    int light_change_interval_count = 0;
    int light_change_interval_ticks = LIGHT_CHANGE_INTERVAL * 1000; // in milliseconds
    int light_change_interval_ticks_remaining = light_change_interval_ticks;
    int light_change_interval_ticks_elapsed = 0;
    int light_change_interval_elapsed_count = 0;

    printf("Traffic light controller started.\n");

    while (1) {
        if (current_light == RED_LIGHT) {
            printf("The light is red.\n");
        } else if (current_light == YELLOW_LIGHT) {
            printf("The light is yellow.\n");
        } else if (current_light == GREEN_LIGHT) {
            printf("The light is green.\n");
        }

        if (light_change_interval_ticks_elapsed >= light_change_interval_ticks) {
            light_change_interval_ticks_elapsed = 0;
            light_change_interval_elapsed_count++;

            if (current_light == RED_LIGHT) {
                current_light = YELLOW_LIGHT;
            } else if (current_light == YELLOW_LIGHT) {
                current_light = GREEN_LIGHT;
            } else if (current_light == GREEN_LIGHT) {
                current_light = RED_LIGHT;
            }

            light_change_count++;
            light_change_interval_ticks_remaining = light_change_interval_ticks;
        }

        light_change_interval_ticks_elapsed += 1000; // in milliseconds
    }

    return 0;
}