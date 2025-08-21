//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define RED_LIGHT 1
#define YELLOW_LIGHT 2
#define GREEN_LIGHT 3
#define PEDESTRIAN_LIGHT 4

int main() {
    int current_light = RED_LIGHT;
    int next_light = GREEN_LIGHT;
    int pedestrian_light = PEDESTRIAN_LIGHT;
    int light_duration = 10; // in seconds
    int pedestrian_duration = 15; // in seconds
    int wait_duration = 3; // in seconds
    int total_duration = light_duration + pedestrian_duration + wait_duration;
    int cycle_count = 0;

    while (1) {
        printf("Cycle %d\n", cycle_count);
        printf("Current light: ");
        switch (current_light) {
            case RED_LIGHT:
                printf("Red\n");
                break;
            case YELLOW_LIGHT:
                printf("Yellow\n");
                break;
            case GREEN_LIGHT:
                printf("Green\n");
                break;
            case PEDESTRIAN_LIGHT:
                printf("Pedestrian\n");
                break;
            default:
                printf("Invalid\n");
        }

        sleep(light_duration);
        current_light = next_light;
        next_light = (next_light + 1) % 4;

        printf("Next light: ");
        switch (next_light) {
            case RED_LIGHT:
                printf("Red\n");
                break;
            case YELLOW_LIGHT:
                printf("Yellow\n");
                break;
            case GREEN_LIGHT:
                printf("Green\n");
                break;
            case PEDESTRIAN_LIGHT:
                printf("Pedestrian\n");
                break;
            default:
                printf("Invalid\n");
        }

        sleep(wait_duration);

        if (next_light == PEDESTRIAN_LIGHT) {
            printf("Pedestrian light active\n");
            sleep(pedestrian_duration);
        }

        cycle_count++;
    }

    return 0;
}