//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 1
#define GREEN_LIGHT 2
#define YELLOW_LIGHT 3
#define PEDESTRIAN_LIGHT 4
#define NUM_LIGHTS 5

int main() {
    int light_states[NUM_LIGHTS] = {RED_LIGHT, RED_LIGHT, RED_LIGHT, RED_LIGHT, PEDESTRIAN_LIGHT};
    int current_light = 0;
    int light_duration[NUM_LIGHTS] = {20, 30, 15, 25, 10};

    while (1) {
        system("clear");
        printf("Current Light: %d\n", light_states[current_light]);
        printf("Light Duration: %d seconds\n", light_duration[current_light]);
        printf("Press enter to change the light...\n");
        getchar();

        if (current_light == NUM_LIGHTS - 1) {
            current_light = 0;
        } else {
            current_light++;
        }

        switch (light_states[current_light]) {
            case RED_LIGHT:
                printf("Red light active...\n");
                break;
            case GREEN_LIGHT:
                printf("Green light active...\n");
                break;
            case YELLOW_LIGHT:
                printf("Yellow light active...\n");
                break;
            case PEDESTRIAN_LIGHT:
                printf("Pedestrian light active...\n");
                break;
            default:
                printf("Invalid light state...\n");
                break;
        }

        int light_duration_seconds = light_duration[current_light] * 1000;
        time_t start_time = time(NULL);
        while (difftime(time(NULL), start_time) < light_duration_seconds) {
            system("clear");
            printf("Current Light: %d\n", light_states[current_light]);
            printf("Light Duration: %d seconds\n", light_duration[current_light]);
            printf("Press enter to change the light...\n");
            getchar();
        }
    }

    return 0;
}