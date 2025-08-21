//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 1
#define YELLOW_LIGHT 2
#define GREEN_LIGHT 3
#define PEDESTRIAN_LIGHT 4
#define NUM_LIGHTS 4

int main() {
    int current_light = RED_LIGHT;
    int light_duration[NUM_LIGHTS] = {10, 5, 15, 30};
    int light_countdown[NUM_LIGHTS] = {0};

    srand(time(NULL));

    // Initialize random seed with current time

    while (1) {
        printf("Current light: %d\n", current_light);

        for (int i = 0; i < NUM_LIGHTS; i++) {
            if (i == current_light) {
                printf("Light %d is on\n", i);
            } else {
                printf("Light %d is off\n", i);
            }
        }

        if (current_light == GREEN_LIGHT) {
            current_light = YELLOW_LIGHT;
        } else if (current_light == YELLOW_LIGHT) {
            current_light = RED_LIGHT;
        } else if (current_light == PEDESTRIAN_LIGHT) {
            current_light = GREEN_LIGHT;
        }

        for (int i = 0; i < NUM_LIGHTS; i++) {
            if (i == current_light) {
                light_countdown[i] = light_duration[i];
            } else {
                light_countdown[i] = 0;
            }
        }

        int max_countdown = light_duration[current_light];

        while (max_countdown > 0) {
            printf("Current countdown: %d\n", max_countdown);
            sleep(1);
            max_countdown--;
        }
    }

    return 0;
}