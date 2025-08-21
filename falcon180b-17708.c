//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 1
#define YELLOW_LIGHT 2
#define GREEN_LIGHT 3
#define PEDESTRIAN_LIGHT 4
#define NUM_LIGHTS 4

#define RED_LIGHT_DURATION 10 // In seconds
#define YELLOW_LIGHT_DURATION 3 // In seconds
#define GREEN_LIGHT_DURATION 20 // In seconds
#define PEDESTRIAN_LIGHT_DURATION 5 // In seconds

int main() {
    int current_light = RED_LIGHT;
    int light_duration[NUM_LIGHTS] = {RED_LIGHT_DURATION, YELLOW_LIGHT_DURATION, GREEN_LIGHT_DURATION, PEDESTRIAN_LIGHT_DURATION};
    int light_countdown[NUM_LIGHTS] = {0, 0, 0, 0};

    srand(time(NULL));

    while(1) {
        printf("Current light: %d\n", current_light);

        for(int i = 0; i < NUM_LIGHTS; i++) {
            if(light_countdown[i] > 0) {
                light_countdown[i]--;
            }
            else {
                light_countdown[i] = light_duration[i];
                current_light = i;
                break;
            }
        }

        switch(current_light) {
            case RED_LIGHT:
                printf("Stop!\n");
                break;
            case YELLOW_LIGHT:
                printf("Slow down!\n");
                break;
            case GREEN_LIGHT:
                printf("Go!\n");
                break;
            case PEDESTRIAN_LIGHT:
                printf("Wait for pedestrians!\n");
                break;
        }

        sleep(1);
    }

    return 0;
}