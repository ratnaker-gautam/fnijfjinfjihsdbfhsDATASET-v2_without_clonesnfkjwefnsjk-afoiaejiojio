//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 0
#define YELLOW_LIGHT 1
#define GREEN_LIGHT 2
#define PEDESTRIAN_LIGHT 3

void traffic_light_controller(int light_type, int duration) {
    switch (light_type) {
        case RED_LIGHT:
            printf("Red light is on...\n");
            sleep(duration);
            printf("Red light is off...\n");
            break;
        case YELLOW_LIGHT:
            printf("Yellow light is on...\n");
            sleep(duration);
            printf("Yellow light is off...\n");
            break;
        case GREEN_LIGHT:
            printf("Green light is on...\n");
            sleep(duration);
            printf("Green light is off...\n");
            break;
        case PEDESTRIAN_LIGHT:
            printf("Pedestrian light is on...\n");
            sleep(duration);
            printf("Pedestrian light is off...\n");
            break;
        default:
            printf("Invalid light type...\n");
            break;
    }
}

int main() {
    int light_type, duration;

    srand(time(NULL));

    while (1) {
        light_type = rand() % 4;
        duration = rand() % 6 + 1;

        traffic_light_controller(light_type, duration);
    }

    return 0;
}