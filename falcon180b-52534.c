//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define RED_LIGHT 1
#define YELLOW_LIGHT 2
#define GREEN_LIGHT 3

int main() {
    int current_light = RED_LIGHT;
    int previous_light = RED_LIGHT;
    int pedestrian_light = RED_LIGHT;
    int emergency_light = RED_LIGHT;
    int cycle_time = 10; // in seconds
    int cycle_count = 0;
    int emergency_count = 0;
    int pedestrian_count = 0;
    int emergency_priority = 0;
    int pedestrian_priority = 0;

    srand(time(0));

    while(1) {
        cycle_count++;

        if(cycle_count >= cycle_time) {
            cycle_count = 0;

            if(current_light == RED_LIGHT) {
                current_light = GREEN_LIGHT;
                previous_light = RED_LIGHT;
            } else if(current_light == YELLOW_LIGHT) {
                current_light = RED_LIGHT;
                previous_light = GREEN_LIGHT;
            } else if(current_light == GREEN_LIGHT) {
                current_light = YELLOW_LIGHT;
                previous_light = GREEN_LIGHT;
            }

            if(emergency_light == RED_LIGHT && emergency_priority == 1) {
                current_light = RED_LIGHT;
                previous_light = GREEN_LIGHT;
            }

            if(pedestrian_light == RED_LIGHT && pedestrian_priority == 1) {
                current_light = RED_LIGHT;
                previous_light = GREEN_LIGHT;
            }
        }

        if(current_light == RED_LIGHT) {
            printf("Traffic light is red.\n");
        } else if(current_light == YELLOW_LIGHT) {
            printf("Traffic light is yellow.\n");
        } else if(current_light == GREEN_LIGHT) {
            printf("Traffic light is green.\n");
        }

        if(emergency_priority == 1) {
            emergency_count++;

            if(emergency_count >= 3) {
                emergency_count = 0;
                emergency_light = GREEN_LIGHT;
                printf("Emergency vehicle passed.\n");
            }
        } else {
            emergency_count = 0;
        }

        if(pedestrian_priority == 1) {
            pedestrian_count++;

            if(pedestrian_count >= 3) {
                pedestrian_count = 0;
                pedestrian_light = GREEN_LIGHT;
                printf("Pedestrian crossing.\n");
            }
        } else {
            pedestrian_count = 0;
        }

        usleep(1000000); // sleep for 1 second
    }

    return 0;
}