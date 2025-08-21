//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 1
#define YELLOW_LIGHT 2
#define GREEN_LIGHT 3

#define RED_LIGHT_DURATION 10
#define YELLOW_LIGHT_DURATION 5
#define GREEN_LIGHT_DURATION 15

int main() {
    int current_light = RED_LIGHT;
    int current_duration = RED_LIGHT_DURATION;
    int total_duration = RED_LIGHT_DURATION + YELLOW_LIGHT_DURATION + GREEN_LIGHT_DURATION;
    int cycle_count = 0;

    while (1) {
        printf("Current light: %d\n", current_light);
        printf("Current duration: %d\n", current_duration);
        printf("Total duration: %d\n", total_duration);
        printf("Cycle count: %d\n", cycle_count);

        if (current_light == RED_LIGHT) {
            printf("Stopping traffic...\n");
        } else if (current_light == YELLOW_LIGHT) {
            printf("Slowing down traffic...\n");
        } else if (current_light == GREEN_LIGHT) {
            printf("Allowing traffic to pass...\n");
        }

        if (current_duration == 0) {
            if (current_light == RED_LIGHT) {
                current_light = GREEN_LIGHT;
            } else if (current_light == YELLOW_LIGHT) {
                current_light = RED_LIGHT;
            } else if (current_light == GREEN_LIGHT) {
                current_light = YELLOW_LIGHT;
            }

            current_duration = total_duration;
            cycle_count++;
        } else {
            current_duration--;
        }

        sleep(1);
    }

    return 0;
}