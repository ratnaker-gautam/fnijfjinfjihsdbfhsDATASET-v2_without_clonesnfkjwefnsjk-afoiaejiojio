//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 1
#define YELLOW_LIGHT 2
#define GREEN_LIGHT 3
#define PEDESTRIAN_LIGHT 4

int main() {
    int current_light = RED_LIGHT;
    int pedestrian_light = PEDESTRIAN_LIGHT;
    int duration_red_light = 30;
    int duration_green_light = 30;
    int duration_yellow_light = 5;
    int duration_pedestrian_light = 20;

    srand(time(NULL));

    while (1) {
        printf("Current light: ");
        switch (current_light) {
            case RED_LIGHT:
                printf("RED\n");
                break;
            case YELLOW_LIGHT:
                printf("YELLOW\n");
                break;
            case GREEN_LIGHT:
                printf("GREEN\n");
                break;
            default:
                printf("INVALID\n");
                break;
        }

        printf("Pedestrian light: ");
        switch (pedestrian_light) {
            case PEDESTRIAN_LIGHT:
                printf("ON\n");
                break;
            default:
                printf("OFF\n");
                break;
        }

        if (current_light == RED_LIGHT) {
            printf("Waiting for %d seconds...\n", duration_red_light);
            sleep(duration_red_light);
            current_light = YELLOW_LIGHT;
            pedestrian_light = PEDESTRIAN_LIGHT;
        } else if (current_light == YELLOW_LIGHT) {
            printf("Waiting for %d seconds...\n", duration_yellow_light);
            sleep(duration_yellow_light);
            current_light = GREEN_LIGHT;
            pedestrian_light = PEDESTRIAN_LIGHT;
        } else if (current_light == GREEN_LIGHT) {
            printf("Waiting for %d seconds...\n", duration_green_light);
            sleep(duration_green_light);
            current_light = RED_LIGHT;
            pedestrian_light = PEDESTRIAN_LIGHT;
        } else if (current_light == PEDESTRIAN_LIGHT) {
            printf("Waiting for %d seconds...\n", duration_pedestrian_light);
            sleep(duration_pedestrian_light);
            current_light = RED_LIGHT;
            pedestrian_light = PEDESTRIAN_LIGHT;
        }
    }

    return 0;
}