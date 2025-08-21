//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 1
#define YELLOW_LIGHT 2
#define GREEN_LIGHT 3
#define PEDESTRIAN_LIGHT 4

#define LIGHT_DURATION 10  // in seconds
#define PEDESTRIAN_DURATION 20  // in seconds

void light_change(int* current_light, int next_light) {
    printf("The light changes from %d to %d\n", *current_light, next_light);
    *current_light = next_light;
}

void pedestrian_light_change(int* current_light, int next_light) {
    printf("The pedestrian light changes from %d to %d\n", *current_light, next_light);
    *current_light = next_light;
}

int main() {
    int current_light = RED_LIGHT;
    int pedestrian_light = PEDESTRIAN_LIGHT;

    srand(time(NULL));

    while (1) {
        int next_light = rand() % 3;  // 0, 1, or 2

        if (next_light == current_light) {
            next_light = (next_light + 1) % 3;
        }

        light_change(&current_light, next_light);
        printf("The traffic light is now %d\n", current_light);

        switch (current_light) {
            case RED_LIGHT:
                printf("Cars must stop\n");
                break;
            case YELLOW_LIGHT:
                printf("Cars must slow down\n");
                break;
            case GREEN_LIGHT:
                printf("Cars can go\n");
                break;
            default:
                break;
        }

        int next_pedestrian_light = rand() % 2;  // 0 or 1

        if (next_pedestrian_light == pedestrian_light) {
            next_pedestrian_light = (next_pedestrian_light + 1) % 2;
        }

        pedestrian_light_change(&pedestrian_light, next_pedestrian_light);
        printf("The pedestrian light is now %d\n", pedestrian_light);

        switch (pedestrian_light) {
            case PEDESTRIAN_LIGHT:
                printf("Pedestrians can cross\n");
                break;
            default:
                break;
        }

        sleep(LIGHT_DURATION);
    }

    return 0;
}