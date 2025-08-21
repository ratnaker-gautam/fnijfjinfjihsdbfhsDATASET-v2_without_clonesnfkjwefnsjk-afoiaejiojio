//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 0
#define YELLOW_LIGHT 1
#define GREEN_LIGHT 2
#define PEDESTRIAN_LIGHT 3
#define NUM_LIGHTS 4

int main() {
    int current_light = RED_LIGHT;
    int light_duration[NUM_LIGHTS] = {5, 3, 7, 2};
    int light_index = 0;
    int pedestrian_light_duration = 10;

    srand(time(NULL));

    while(1) {
        printf("Current light: %d\n", current_light);

        if(current_light == RED_LIGHT) {
            printf("STOP!\n");
        }
        else if(current_light == YELLOW_LIGHT) {
            printf("SLOW DOWN!\n");
        }
        else if(current_light == GREEN_LIGHT) {
            printf("GO!\n");
        }
        else if(current_light == PEDESTRIAN_LIGHT) {
            printf("PEDESTRIAN CROSSING!\n");
        }

        // Change the light after a random duration
        light_duration[light_index] = rand() % 10 + 1;
        light_index = (light_index + 1) % NUM_LIGHTS;
        usleep(light_duration[light_index] * 1000000);

        // Change to pedestrian light after a fixed duration
        if(current_light!= PEDESTRIAN_LIGHT) {
            usleep(pedestrian_light_duration * 1000000);
            current_light = PEDESTRIAN_LIGHT;
        }
        else {
            current_light = (current_light + 1) % NUM_LIGHTS;
        }
    }

    return 0;
}