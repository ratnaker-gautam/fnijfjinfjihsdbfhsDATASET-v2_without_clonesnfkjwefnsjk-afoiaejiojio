//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED 1
#define YELLOW 2
#define GREEN 3
#define PEDESTRIAN 4
#define NUM_LIGHTS 5

int main() {
    int light_state[NUM_LIGHTS] = {RED, RED, RED, RED, PEDESTRIAN};
    int light_duration[NUM_LIGHTS] = {10, 10, 10, 10, 10};
    int current_light = 0;
    int light_timer = 0;

    srand(time(NULL));

    while (1) {
        printf("Current light: %d\n", current_light);
        switch (light_state[current_light]) {
            case RED:
                printf("Light is red\n");
                break;
            case YELLOW:
                printf("Light is yellow\n");
                break;
            case GREEN:
                printf("Light is green\n");
                break;
            case PEDESTRIAN:
                printf("Light is for pedestrians\n");
                break;
        }

        light_timer++;

        if (light_timer == light_duration[current_light]) {
            light_timer = 0;

            switch (light_state[current_light]) {
                case RED:
                    light_state[current_light] = GREEN;
                    break;
                case GREEN:
                    light_state[current_light] = YELLOW;
                    break;
                case YELLOW:
                    light_state[current_light] = RED;
                    break;
                case PEDESTRIAN:
                    light_state[current_light] = RED;
                    break;
            }

            current_light++;

            if (current_light == NUM_LIGHTS) {
                current_light = 0;
            }
        }

        sleep(1);
    }

    return 0;
}