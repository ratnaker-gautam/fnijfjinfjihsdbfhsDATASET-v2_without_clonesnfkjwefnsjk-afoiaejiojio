//Falcon2-11B DATASET v1.0 Category: Traffic Flow Simulation ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(0));  // seed random number generator with current time
    int num_vehicles = 100;
    int num_lanes = 4;
    int vehicles_per_lane = num_vehicles / num_lanes;
    int max_speed = 60;
    int current_speed[num_vehicles];
    int distance_traveled[num_vehicles];
    int time_passed = 0;
    int i;

    for (i = 0; i < num_vehicles; i++) {
        current_speed[i] = 0;
        distance_traveled[i] = 0;
    }

    while (time_passed < 60) {  // simulate 1 minute of traffic flow
        int j;
        for (j = 0; j < num_vehicles; j++) {
            int direction = rand() % 2;  // randomly choose direction of movement
            if (direction) {  // move forward
                current_speed[j] += (rand() % 30) + 1;
                distance_traveled[j] += current_speed[j];
            } else {  // move backward
                current_speed[j] -= (rand() % 30) + 1;
                distance_traveled[j] -= current_speed[j];
            }
            if (current_speed[j] < 0) {  // enforce minimum speed of 0
                current_speed[j] = 0;
            }
            if (distance_traveled[j] > max_speed) {  // enforce maximum speed of 60
                distance_traveled[j] = max_speed;
                current_speed[j] = distance_traveled[j];
            }
        }
        time_passed++;
    }

    // print results
    int total_distance = 0;
    for (i = 0; i < num_vehicles; i++) {
        printf("%d ", distance_traveled[i]);
        total_distance += distance_traveled[i];
    }
    printf("\nTotal distance traveled: %d\n", total_distance);

    return 0;
}