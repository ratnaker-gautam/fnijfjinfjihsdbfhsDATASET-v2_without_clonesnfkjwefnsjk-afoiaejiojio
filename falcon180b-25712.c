//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 1
#define YELLOW_LIGHT 2
#define GREEN_LIGHT 3
#define PEDESTRIAN_LIGHT 4

#define LIGHT_DURATION 10 // seconds
#define PEDESTRIAN_CROSSING_DURATION 20 // seconds

void traffic_light_controller(int light_type) {
    switch(light_type) {
        case RED_LIGHT:
            printf("The red light is on. All vehicles must stop.\n");
            break;
        case YELLOW_LIGHT:
            printf("The yellow light is on. Vehicles should prepare to stop.\n");
            break;
        case GREEN_LIGHT:
            printf("The green light is on. Vehicles can proceed.\n");
            break;
        case PEDESTRIAN_LIGHT:
            printf("The pedestrian light is on. Pedestrians can cross.\n");
            break;
        default:
            printf("Invalid light type.\n");
            break;
    }
}

void main() {
    int light_type = RED_LIGHT;
    int pedestrian_light_type = PEDESTRIAN_LIGHT;

    while(1) {
        traffic_light_controller(light_type);

        switch(light_type) {
            case RED_LIGHT:
                light_type = GREEN_LIGHT;
                break;
            case YELLOW_LIGHT:
                light_type = RED_LIGHT;
                break;
            case GREEN_LIGHT:
                light_type = YELLOW_LIGHT;
                break;
            default:
                break;
        }

        switch(pedestrian_light_type) {
            case PEDESTRIAN_LIGHT:
                pedestrian_light_type = RED_LIGHT;
                break;
            default:
                break;
        }

        sleep(LIGHT_DURATION);
    }
}