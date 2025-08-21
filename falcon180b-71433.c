//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_LIGHTS 4
#define RED_LIGHT 0
#define YELLOW_LIGHT 1
#define GREEN_LIGHT 2
#define LIGHT_DURATION 10

int main() {
    int current_light = RED_LIGHT;
    int light_duration = LIGHT_DURATION;
    int num_cars = 0;
    int car_wait = 0;
    int car_count = 0;
    int car_wait_time = 5; // seconds

    int lights[NUM_LIGHTS] = {RED_LIGHT, YELLOW_LIGHT, GREEN_LIGHT, RED_LIGHT};

    srand(time(NULL));
    printf("Starting traffic light controller...\n");

    while (1) {
        printf("Current light: %d\n", lights[current_light]);
        fflush(stdout);

        if (current_light == RED_LIGHT) {
            printf("Stop! Red light.\n");
        } else if (current_light == YELLOW_LIGHT) {
            printf("Slow down! Yellow light.\n");
        } else if (current_light == GREEN_LIGHT) {
            printf("Go! Green light.\n");
        }

        if (++car_wait >= car_wait_time) {
            car_wait = 0;
            car_count++;

            if (current_light == RED_LIGHT) {
                printf("Car %d waiting at red light.\n", car_count);
            } else if (current_light == YELLOW_LIGHT) {
                printf("Car %d waiting at yellow light.\n", car_count);
            } else if (current_light == GREEN_LIGHT) {
                printf("Car %d waiting at green light.\n", car_count);
            }
        }

        if (++num_cars >= 10) {
            num_cars = 0;
            current_light = (current_light + 1) % NUM_LIGHTS;

            if (current_light == RED_LIGHT) {
                printf("Switching to red light.\n");
            } else if (current_light == YELLOW_LIGHT) {
                printf("Switching to yellow light.\n");
            } else if (current_light == GREEN_LIGHT) {
                printf("Switching to green light.\n");
            }
        }

        sleep(light_duration);
    }

    return 0;
}