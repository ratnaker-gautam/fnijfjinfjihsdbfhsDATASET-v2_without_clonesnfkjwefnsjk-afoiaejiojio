//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 1
#define YELLOW_LIGHT 2
#define GREEN_LIGHT 3
#define PEDESTRIAN_LIGHT 4
#define RED_LIGHT_DURATION 30
#define YELLOW_LIGHT_DURATION 5
#define GREEN_LIGHT_DURATION 20
#define PEDESTRIAN_LIGHT_DURATION 15
#define TOTAL_DURATION (RED_LIGHT_DURATION + YELLOW_LIGHT_DURATION + GREEN_LIGHT_DURATION + PEDESTRIAN_LIGHT_DURATION)

void display_light(int light) {
    switch (light) {
        case RED_LIGHT:
            printf("Red light\n");
            break;
        case YELLOW_LIGHT:
            printf("Yellow light\n");
            break;
        case GREEN_LIGHT:
            printf("Green light\n");
            break;
        case PEDESTRIAN_LIGHT:
            printf("Pedestrian light\n");
            break;
        default:
            printf("Invalid light\n");
            break;
    }
}

int main() {
    int current_light = RED_LIGHT;
    int duration = RED_LIGHT_DURATION;
    int pedestrian_duration = 0;

    srand(time(NULL));

    while (1) {
        printf("Current light: ");
        display_light(current_light);

        if (current_light == RED_LIGHT) {
            printf("Stopping traffic\n");
        } else if (current_light == GREEN_LIGHT) {
            printf("Allowing traffic to pass\n");
        } else if (current_light == YELLOW_LIGHT) {
            printf("Warning drivers to slow down\n");
        } else if (current_light == PEDESTRIAN_LIGHT) {
            printf("Allowing pedestrians to cross\n");
        }

        if (duration == 0) {
            current_light = (current_light + 1) % 4;
            duration = TOTAL_DURATION;
        } else {
            duration--;
        }

        if (current_light == PEDESTRIAN_LIGHT) {
            pedestrian_duration--;
            if (pedestrian_duration == 0) {
                current_light = (current_light + 1) % 4;
                duration = TOTAL_DURATION;
                pedestrian_duration = PEDESTRIAN_LIGHT_DURATION;
            }
        }

        sleep(1);
    }

    return 0;
}