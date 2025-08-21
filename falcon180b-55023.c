//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GREEN_LIGHT 1
#define YELLOW_LIGHT 2
#define RED_LIGHT 3
#define PEDESTRIAN_LIGHT 4

int main() {
    int current_light = GREEN_LIGHT;
    int pedestrian_light = PEDESTRIAN_LIGHT;

    while (1) {
        switch (current_light) {
            case GREEN_LIGHT:
                printf("Green light is on\n");
                pedestrian_light = RED_LIGHT;
                break;
            case YELLOW_LIGHT:
                printf("Yellow light is on\n");
                pedestrian_light = RED_LIGHT;
                break;
            case RED_LIGHT:
                printf("Red light is on\n");
                pedestrian_light = GREEN_LIGHT;
                break;
            default:
                printf("Invalid light\n");
                break;
        }

        switch (pedestrian_light) {
            case GREEN_LIGHT:
                printf("Pedestrian light is on\n");
                break;
            case YELLOW_LIGHT:
                printf("Pedestrian light is on\n");
                break;
            case RED_LIGHT:
                printf("Pedestrian light is on\n");
                break;
            default:
                printf("Invalid pedestrian light\n");
                break;
        }

        sleep(1); // Sleep for 1 second

        current_light = (current_light + 1) % 3; // Change the current light
        pedestrian_light = (pedestrian_light + 1) % 4; // Change the pedestrian light
    }

    return 0;
}