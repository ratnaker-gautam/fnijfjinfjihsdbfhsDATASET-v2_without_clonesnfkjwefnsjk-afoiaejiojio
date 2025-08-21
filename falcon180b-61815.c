//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED "RED"
#define YELLOW "YELLOW"
#define GREEN "GREEN"

#define RED_LIGHT 0
#define YELLOW_LIGHT 1
#define GREEN_LIGHT 2

int main() {

    int current_light = RED_LIGHT;
    int next_light = YELLOW_LIGHT;
    int light_duration = 10; // In seconds
    int pedestrian_duration = 20; // In seconds

    while (1) {

        switch (current_light) {

            case RED_LIGHT:
                printf("The current traffic light is RED\n");
                break;

            case YELLOW_LIGHT:
                printf("The current traffic light is YELLOW\n");
                break;

            case GREEN_LIGHT:
                printf("The current traffic light is GREEN\n");
                break;

            default:
                printf("Invalid traffic light\n");
        }

        sleep(light_duration);

        switch (next_light) {

            case RED_LIGHT:
                printf("The next traffic light is RED\n");
                break;

            case YELLOW_LIGHT:
                printf("The next traffic light is YELLOW\n");
                break;

            case GREEN_LIGHT:
                printf("The next traffic light is GREEN\n");
                break;

            default:
                printf("Invalid traffic light\n");
        }

        sleep(light_duration);

        current_light = next_light;
        next_light = (next_light + 1) % 3;

        sleep(pedestrian_duration);
    }

    return 0;
}