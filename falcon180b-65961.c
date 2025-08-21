//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 1
#define YELLOW_LIGHT 2
#define GREEN_LIGHT 3
#define PEDESTRIAN_LIGHT 4

#define LIGHT_INTERVAL_SECONDS 10
#define PEDESTRIAN_INTERVAL_SECONDS 30

int main() {
    int current_light = RED_LIGHT;
    int pedestrian_light = PEDESTRIAN_LIGHT;
    time_t start_time = time(NULL);

    while (1) {
        time_t current_time = time(NULL);
        int elapsed_seconds = difftime(current_time, start_time);

        if (elapsed_seconds >= LIGHT_INTERVAL_SECONDS) {
            if (current_light == RED_LIGHT) {
                current_light = GREEN_LIGHT;
                pedestrian_light = PEDESTRIAN_LIGHT;
            } else if (current_light == GREEN_LIGHT) {
                current_light = YELLOW_LIGHT;
                pedestrian_light = PEDESTRIAN_LIGHT;
            } else if (current_light == YELLOW_LIGHT) {
                current_light = RED_LIGHT;
                pedestrian_light = PEDESTRIAN_LIGHT;
            }
        }

        if (elapsed_seconds >= PEDESTRIAN_INTERVAL_SECONDS) {
            if (pedestrian_light == PEDESTRIAN_LIGHT) {
                pedestrian_light = RED_LIGHT;
            } else if (pedestrian_light == RED_LIGHT) {
                pedestrian_light = GREEN_LIGHT;
            }
        }

        printf("Current light: ");
        switch (current_light) {
            case RED_LIGHT:
                printf("red\n");
                break;
            case YELLOW_LIGHT:
                printf("yellow\n");
                break;
            case GREEN_LIGHT:
                printf("green\n");
                break;
            default:
                printf("unknown\n");
                break;
        }

        printf("Pedestrian light: ");
        switch (pedestrian_light) {
            case PEDESTRIAN_LIGHT:
                printf("off\n");
                break;
            case RED_LIGHT:
                printf("red\n");
                break;
            case GREEN_LIGHT:
                printf("green\n");
                break;
            default:
                printf("unknown\n");
                break;
        }

        fflush(stdout);
        sleep(1);
    }

    return 0;
}