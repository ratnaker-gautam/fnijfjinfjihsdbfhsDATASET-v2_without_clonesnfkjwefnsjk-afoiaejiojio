//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 0
#define YELLOW_LIGHT 1
#define GREEN_LIGHT 2
#define PEDESTRIAN_LIGHT 3
#define NUM_LIGHTS 4

int main() {
    enum light_state {
        OFF = 0,
        ON = 1
    };

    enum light_state lights[NUM_LIGHTS] = {OFF, OFF, OFF, OFF};
    int current_light = 0;
    int light_duration = 5; // in seconds
    int pedestrian_duration = 10; // in seconds
    int num_cycles = 0;
    int num_pedestrian_cycles = 0;

    srand(time(NULL));

    while (1) {
        lights[current_light] = OFF;
        current_light = (current_light + 1) % NUM_LIGHTS;

        if (current_light == PEDESTRIAN_LIGHT) {
            lights[current_light] = ON;
            num_pedestrian_cycles++;

            if (num_pedestrian_cycles == 3) {
                lights[current_light] = OFF;
                num_pedestrian_cycles = 0;
            }
        } else {
            lights[current_light] = ON;

            int duration = light_duration + rand() % (light_duration / 2);

            printf("Light %d is on for %d seconds.\n", current_light, duration);

            sleep(duration);
            lights[current_light] = OFF;
        }

        if (++num_cycles == 10) {
            printf("10 cycles completed.\n");
            num_cycles = 0;
        }
    }

    return 0;
}