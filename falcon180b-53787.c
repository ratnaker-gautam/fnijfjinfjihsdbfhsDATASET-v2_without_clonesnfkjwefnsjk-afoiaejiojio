//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GREEN 1
#define YELLOW 2
#define RED 3
#define PEDESTRIAN 4
#define NUM_LIGHTS 4

int main() {
    int state[NUM_LIGHTS] = {GREEN, GREEN, GREEN, GREEN};
    int lightIndex = 0;
    int pedestrianState = PEDESTRIAN;
    int duration[NUM_LIGHTS] = {10, 20, 30, 40};
    int i;

    // initialize random seed
    srand(time(0));

    while(1) {
        for(i = 0; i < NUM_LIGHTS; i++) {
            // change light state
            if(state[i] == GREEN) {
                state[i] = YELLOW;
            } else if(state[i] == YELLOW) {
                state[i] = RED;
            } else if(state[i] == RED) {
                state[i] = GREEN;
            }
        }

        // change pedestrian state
        if(pedestrianState == PEDESTRIAN) {
            pedestrianState = GREEN;
        } else if(pedestrianState == GREEN) {
            pedestrianState = YELLOW;
        } else if(pedestrianState == YELLOW) {
            pedestrianState = RED;
        } else if(pedestrianState == RED) {
            pedestrianState = PEDESTRIAN;
        }

        // print light states
        printf("Light states: ");
        for(i = 0; i < NUM_LIGHTS; i++) {
            printf("%d ", state[i]);
        }
        printf("\n");

        // print pedestrian state
        printf("Pedestrian state: %d\n", pedestrianState);

        // pause for a random duration
        usleep(duration[lightIndex] * 1000000);
        lightIndex++;
        if(lightIndex >= NUM_LIGHTS) {
            lightIndex = 0;
        }
    }

    return 0;
}