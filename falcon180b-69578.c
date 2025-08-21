//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT_DURATION 10
#define GREEN_LIGHT_DURATION 20
#define YELLOW_LIGHT_DURATION 5
#define PEDESTRIAN_CROSS_DURATION 15

typedef enum {
    RED_LIGHT,
    GREEN_LIGHT,
    YELLOW_LIGHT,
    PEDESTRIAN_CROSS
} TrafficLightState;

void traffic_light_controller(TrafficLightState* state, int pedestrian_button_pressed) {
    if (*state == RED_LIGHT) {
        printf("Traffic light is red. Pedestrians can cross.\n");
        if (pedestrian_button_pressed) {
            printf("Pedestrian button pressed. Switching to yellow light.\n");
            *state = YELLOW_LIGHT;
        }
    } else if (*state == YELLOW_LIGHT) {
        printf("Traffic light is yellow. Pedestrians can cross.\n");
        if (pedestrian_button_pressed) {
            printf("Pedestrian button pressed. Switching to green light.\n");
            *state = GREEN_LIGHT;
        } else {
            printf("Switching to red light.\n");
            *state = RED_LIGHT;
        }
    } else if (*state == GREEN_LIGHT) {
        printf("Traffic light is green. Pedestrians cannot cross.\n");
        if (pedestrian_button_pressed) {
            printf("Pedestrian button pressed. Switching to yellow light.\n");
            *state = YELLOW_LIGHT;
        } else {
            printf("Switching to red light.\n");
            *state = RED_LIGHT;
        }
    } else if (*state == PEDESTRIAN_CROSS) {
        printf("Pedestrians can cross.\n");
        if (pedestrian_button_pressed) {
            printf("Pedestrian button pressed. Switching to green light.\n");
            *state = GREEN_LIGHT;
        } else {
            printf("Switching to red light.\n");
            *state = RED_LIGHT;
        }
    }
}

int main() {
    srand(time(NULL));

    TrafficLightState state = RED_LIGHT;
    int pedestrian_button_pressed = 0;

    while (1) {
        traffic_light_controller(&state, pedestrian_button_pressed);

        int choice = rand() % 3;
        if (choice == 0) {
            pedestrian_button_pressed = 1;
        } else if (choice == 1) {
            pedestrian_button_pressed = 0;
        }

        printf("\n");
        sleep(1);
    }

    return 0;
}