//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define RED_LIGHT 1
#define YELLOW_LIGHT 2
#define GREEN_LIGHT 3
#define PEDESTRIAN_LIGHT 4
#define MAX_LIGHTS 5
#define MAX_CYCLES 5
#define DELAY 1

int main() {
    int light_status[MAX_LIGHTS] = {RED_LIGHT, YELLOW_LIGHT, GREEN_LIGHT, PEDESTRIAN_LIGHT};
    int current_cycle = 0;
    int current_light = 0;
    int max_wait_time = 3;
    int wait_time = 0;

    srand(time(NULL));

    while (true) {
        printf("\nCycle %d begins...\n", current_cycle + 1);
        for (int i = 0; i < MAX_LIGHTS; i++) {
            if (i == current_light) {
                printf("%d: %s\n", i, (light_status[i] == RED_LIGHT)? "Red" : (light_status[i] == YELLOW_LIGHT)? "Yellow" : (light_status[i] == GREEN_LIGHT)? "Green" : "Pedestrian");
            } else {
                printf("%d: Unknown\n", i);
            }
        }

        for (int i = 0; i < MAX_LIGHTS; i++) {
            if (light_status[i] == RED_LIGHT) {
                light_status[i] = GREEN_LIGHT;
            } else if (light_status[i] == GREEN_LIGHT) {
                light_status[i] = YELLOW_LIGHT;
            } else if (light_status[i] == YELLOW_LIGHT) {
                light_status[i] = RED_LIGHT;
            } else if (light_status[i] == PEDESTRIAN_LIGHT) {
                light_status[i] = GREEN_LIGHT;
            }
        }

        current_light++;
        if (current_light == MAX_LIGHTS) {
            current_light = 0;
            current_cycle++;
            if (current_cycle == MAX_CYCLES) {
                current_cycle = 0;
            }
        }

        wait_time = rand() % max_wait_time;
        printf("\nWaiting for %d seconds...\n", wait_time);
        sleep(wait_time);
    }

    return 0;
}