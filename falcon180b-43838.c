//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 0
#define YELLOW_LIGHT 1
#define GREEN_LIGHT 2
#define PEDESTRIAN_LIGHT 3

#define LIGHT_DURATION 5
#define PEDESTRIAN_DURATION 10
#define TOTAL_LIGHTS 4

int main() {
    int light_state = RED_LIGHT;
    int pedestrian_state = PEDESTRIAN_LIGHT;
    int light_duration_counter = 0;
    int pedestrian_duration_counter = 0;
    int total_lights_counter = 0;

    srand(time(NULL));

    while(1) {
        printf("\n");
        for(int i = 0; i < TOTAL_LIGHTS; i++) {
            if(i == light_state) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");

        if(light_state == RED_LIGHT) {
            printf("Red Light\n");
        } else if(light_state == YELLOW_LIGHT) {
            printf("Yellow Light\n");
        } else if(light_state == GREEN_LIGHT) {
            printf("Green Light\n");
        }

        if(pedestrian_state == PEDESTRIAN_LIGHT) {
            printf("Pedestrian Light\n");
        }

        if(light_duration_counter == LIGHT_DURATION) {
            light_duration_counter = 0;
            if(light_state == RED_LIGHT) {
                light_state = GREEN_LIGHT;
            } else if(light_state == GREEN_LIGHT) {
                light_state = YELLOW_LIGHT;
            } else {
                light_state = RED_LIGHT;
            }
            total_lights_counter++;
        }

        if(pedestrian_duration_counter == PEDESTRIAN_DURATION) {
            pedestrian_duration_counter = 0;
            if(pedestrian_state == PEDESTRIAN_LIGHT) {
                pedestrian_state = 0;
            } else {
                pedestrian_state = PEDESTRIAN_LIGHT;
            }
        }

        light_duration_counter++;
        pedestrian_duration_counter++;

        if(total_lights_counter == TOTAL_LIGHTS) {
            total_lights_counter = 0;
        }
    }

    return 0;
}