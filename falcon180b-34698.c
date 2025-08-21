//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 0
#define YELLOW_LIGHT 1
#define GREEN_LIGHT 2

#define CROSS_ROAD_LIGHT 0
#define PEDESTRIAN_LIGHT 1

void traffic_light_controller(int light_type, int state) {
    switch (light_type) {
        case CROSS_ROAD_LIGHT:
            if (state == RED_LIGHT) {
                printf("Cross road light is red.\n");
            } else if (state == YELLOW_LIGHT) {
                printf("Cross road light is yellow.\n");
            } else if (state == GREEN_LIGHT) {
                printf("Cross road light is green.\n");
            }
            break;
        case PEDESTRIAN_LIGHT:
            if (state == RED_LIGHT) {
                printf("Pedestrian light is red.\n");
            } else if (state == YELLOW_LIGHT) {
                printf("Pedestrian light is yellow.\n");
            } else if (state == GREEN_LIGHT) {
                printf("Pedestrian light is green.\n");
            }
            break;
        default:
            printf("Invalid light type.\n");
            break;
    }
}

int main() {
    int light_type = CROSS_ROAD_LIGHT;
    int state = RED_LIGHT;

    srand(time(NULL));

    while (1) {
        int random_state = rand() % 3;

        if (random_state == state) {
            printf("No change in light state.\n");
        } else {
            state = random_state;
            traffic_light_controller(light_type, state);
        }

        sleep(1);
    }

    return 0;
}