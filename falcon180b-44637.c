//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 1
#define YELLOW_LIGHT 2
#define GREEN_LIGHT 3
#define PEDESTRIAN_LIGHT 4

#define LIGHT_DURATION 10
#define PEDESTRIAN_DURATION 20
#define NUM_LIGHTS 4
#define NUM_PEDESTRIANS 2

int main() {
    int current_light = GREEN_LIGHT;
    int current_pedestrian = 0;
    int light_duration_counter = 0;
    int pedestrian_duration_counter = 0;

    printf("Traffic light controller started\n");

    while (1) {
        // Change the light every LIGHT_DURATION seconds
        if (light_duration_counter == LIGHT_DURATION) {
            current_light++;
            light_duration_counter = 0;

            if (current_light > NUM_LIGHTS) {
                current_light = GREEN_LIGHT;
            }

            printf("Light changed to %d\n", current_light);
        }
        light_duration_counter++;

        // Allow pedestrians to cross every PEDESTRIAN_DURATION seconds
        if (pedestrian_duration_counter == PEDESTRIAN_DURATION) {
            current_pedestrian++;
            pedestrian_duration_counter = 0;

            if (current_pedestrian > NUM_PEDESTRIANS) {
                current_pedestrian = 0;
            }

            printf("Pedestrian %d crossing\n", current_pedestrian);
        }
        pedestrian_duration_counter++;

        sleep(1);
    }

    return 0;
}