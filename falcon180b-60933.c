//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 0
#define YELLOW_LIGHT 1
#define GREEN_LIGHT 2

#define PEDESTRIAN_LIGHT 3
#define PEDESTRIAN_RED_LIGHT 0
#define PEDESTRIAN_GREEN_LIGHT 1

#define LIGHT_CHANGE_INTERVAL 5 // in seconds

void traffic_light_controller(int* light_state, int* pedestrian_light_state) {
    int current_light_state = *light_state;
    int current_pedestrian_light_state = *pedestrian_light_state;

    while (1) {
        switch (current_light_state) {
            case RED_LIGHT:
                printf("The light is red.\n");
                current_light_state = YELLOW_LIGHT;
                break;
            case YELLOW_LIGHT:
                printf("The light is yellow.\n");
                current_light_state = GREEN_LIGHT;
                break;
            case GREEN_LIGHT:
                printf("The light is green.\n");
                current_light_state = RED_LIGHT;
                break;
            default:
                printf("Invalid light state.\n");
                return;
        }

        switch (current_pedestrian_light_state) {
            case PEDESTRIAN_RED_LIGHT:
                printf("The pedestrian light is red.\n");
                current_pedestrian_light_state = PEDESTRIAN_GREEN_LIGHT;
                break;
            case PEDESTRIAN_GREEN_LIGHT:
                printf("The pedestrian light is green.\n");
                current_pedestrian_light_state = PEDESTRIAN_RED_LIGHT;
                break;
            default:
                printf("Invalid pedestrian light state.\n");
                return;
        }

        sleep(LIGHT_CHANGE_INTERVAL);
    }
}

int main() {
    int light_state = RED_LIGHT;
    int pedestrian_light_state = PEDESTRIAN_RED_LIGHT;

    traffic_light_controller(&light_state, &pedestrian_light_state);

    return 0;
}