//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define RED_LIGHT 0
#define YELLOW_LIGHT 1
#define GREEN_LIGHT 2

#define RED_LIGHT_DURATION 10
#define YELLOW_LIGHT_DURATION 5
#define GREEN_LIGHT_DURATION 15

void initialize_traffic_lights(void) {
    printf("Initializing traffic lights...\n");
    fflush(stdout);
}

void activate_traffic_lights(int duration) {
    printf("Activating traffic lights for %d seconds...\n", duration);
    fflush(stdout);
}

void deactivate_traffic_lights(void) {
    printf("Deactivating traffic lights...\n");
    fflush(stdout);
}

int main(void) {
    int duration = 0;
    int current_light = RED_LIGHT;

    printf("Welcome to the futuristic traffic light controller!\n");
    fflush(stdout);

    initialize_traffic_lights();

    while (true) {
        switch (current_light) {
            case RED_LIGHT:
                activate_traffic_lights(RED_LIGHT_DURATION);
                current_light = YELLOW_LIGHT;
                break;

            case YELLOW_LIGHT:
                activate_traffic_lights(YELLOW_LIGHT_DURATION);
                current_light = GREEN_LIGHT;
                break;

            case GREEN_LIGHT:
                activate_traffic_lights(GREEN_LIGHT_DURATION);
                current_light = RED_LIGHT;
                break;

            default:
                printf("Error: Invalid traffic light state.\n");
                fflush(stdout);
                return 1;
        }

        duration += RED_LIGHT_DURATION + YELLOW_LIGHT_DURATION + GREEN_LIGHT_DURATION;
        deactivate_traffic_lights();
        sleep(duration);
    }

    return 0;
}