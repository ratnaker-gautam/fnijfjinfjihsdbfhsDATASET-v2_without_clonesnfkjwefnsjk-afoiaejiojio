//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED 0
#define YELLOW 1
#define GREEN 2
#define PEDESTRIAN_RED 3
#define PEDESTRIAN_GREEN 4
#define NUM_LIGHTS 5

int main() {
    int lights[NUM_LIGHTS] = {RED, YELLOW, GREEN, PEDESTRIAN_RED, PEDESTRIAN_GREEN};
    int current_light = 0;
    int light_duration = 5; // seconds
    int pedestrian_duration = 10; // seconds
    int num_iterations = 0;

    srand(time(NULL));

    while (1) {
        printf("Light %d is active.\n", lights[current_light]);
        fflush(stdout);

        switch (lights[current_light]) {
            case RED:
                printf("Cars must stop.\n");
                fflush(stdout);
                break;
            case YELLOW:
                printf("Cars must slow down.\n");
                fflush(stdout);
                break;
            case GREEN:
                printf("Cars can go.\n");
                fflush(stdout);
                break;
            case PEDESTRIAN_RED:
                printf("Pedestrians must stop.\n");
                fflush(stdout);
                break;
            case PEDESTRIAN_GREEN:
                printf("Pedestrians can cross.\n");
                fflush(stdout);
                break;
        }

        sleep(light_duration);

        current_light = (current_light + 1) % NUM_LIGHTS;
        num_iterations++;

        if (num_iterations == 20) {
            lights[current_light] = PEDESTRIAN_RED;
            light_duration = pedestrian_duration;
            num_iterations = 0;
        }
    }

    return 0;
}