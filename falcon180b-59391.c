//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 1
#define YELLOW_LIGHT 2
#define GREEN_LIGHT 3
#define PEDESTRIAN_LIGHT 4
#define RED_PEDESTRIAN_LIGHT 5
#define YELLOW_PEDESTRIAN_LIGHT 6
#define GREEN_PEDESTRIAN_LIGHT 7

int main() {
    int current_light = RED_LIGHT;
    int pedestrian_light = RED_PEDESTRIAN_LIGHT;
    int duration = 10; // seconds
    int count = 0;

    while (count < 10) {
        switch (current_light) {
            case RED_LIGHT:
                printf("Red light for cars. Green light for pedestrians.\n");
                break;

            case YELLOW_LIGHT:
                printf("Yellow light for cars. Red light for pedestrians.\n");
                break;

            case GREEN_LIGHT:
                printf("Green light for cars. Red light for pedestrians.\n");
                break;

            case PEDESTRIAN_LIGHT:
                printf("Red light for cars. Green light for pedestrians.\n");
                break;

            case RED_PEDESTRIAN_LIGHT:
                printf("Red light for cars. Red light for pedestrians.\n");
                break;

            case YELLOW_PEDESTRIAN_LIGHT:
                printf("Yellow light for cars. Red light for pedestrians.\n");
                break;

            case GREEN_PEDESTRIAN_LIGHT:
                printf("Green light for cars. Red light for pedestrians.\n");
                break;

            default:
                printf("Invalid light.\n");
        }

        current_light++;
        count++;

        if (count == duration) {
            count = 0;
        }

        if (current_light == GREEN_LIGHT) {
            pedestrian_light = RED_PEDESTRIAN_LIGHT;
        } else if (current_light == YELLOW_LIGHT) {
            pedestrian_light = YELLOW_PEDESTRIAN_LIGHT;
        } else if (current_light == RED_LIGHT) {
            pedestrian_light = GREEN_PEDESTRIAN_LIGHT;
        } else {
            pedestrian_light = RED_PEDESTRIAN_LIGHT;
        }
    }

    return 0;
}