//Falcon2-11B DATASET v1.0 Category: Traffic Flow Simulation ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_LENGTH 10000

struct vehicle {
    int id;
    int speed;
    int lane;
    int time_entered;
    int time_left;
};

int main(void) {
    int num_vehicles = 100;
    struct vehicle vehicles[MAX_LENGTH];
    int num_vehicles_entered = 0;
    int num_vehicles_left = 0;
    int num_vehicles_in_street = 0;
    int num_vehicles_in_lane[4] = {0, 0, 0, 0};
    int num_vehicles_in_lane_each_time[4] = {0, 0, 0, 0};
    int time_passed = 0;

    srand(time(NULL));

    printf("Initializing traffic simulation...\n");
    for (int i = 0; i < num_vehicles; i++) {
        vehicles[i].id = i + 1;
        vehicles[i].speed = (rand() % 10) + 1;
        vehicles[i].lane = rand() % 4 + 1;
        vehicles[i].time_entered = -1;
        vehicles[i].time_left = -1;
    }

    printf("Simulating traffic flow...\n");
    while (num_vehicles_in_street < num_vehicles) {
        int max_vehicles_in_street = MAX_LENGTH - 1;
        int max_vehicles_in_lane = 0;
        int max_vehicles_in_lane_each_time = 0;

        printf("\nTime: %d\n", time_passed);
        for (int i = 0; i < num_vehicles; i++) {
            if (vehicles[i].time_entered == -1) {
                vehicles[i].time_entered = time_passed;
                vehicles[i].time_left = 0;
                vehicles[i].speed = (rand() % 10) + 1;
                vehicles[i].lane = rand() % 4 + 1;
                num_vehicles_entered++;
                printf("Entering vehicle %d at time %d into lane %d\n",
                       vehicles[i].id, time_passed, vehicles[i].lane);
            } else if (vehicles[i].time_left == -1) {
                vehicles[i].time_left = time_passed + rand() % 20;
                num_vehicles_left++;
                printf("Leaving vehicle %d at time %d from lane %d\n",
                       vehicles[i].id, time_passed, vehicles[i].lane);
            }

            if (vehicles[i].time_left > time_passed) {
                if (num_vehicles_in_lane[vehicles[i].lane] < max_vehicles_in_lane) {
                    num_vehicles_in_lane[vehicles[i].lane]++;
                    max_vehicles_in_lane++;
                    if (num_vehicles_in_lane[vehicles[i].lane] > max_vehicles_in_lane_each_time) {
                        max_vehicles_in_lane_each_time = num_vehicles_in_lane[vehicles[i].lane];
                    }
                }
            } else {
                if (vehicles[i].lane == 1 || vehicles[i].lane == 2) {
                    num_vehicles_in_lane[vehicles[i].lane - 1]++;
                } else if (vehicles[i].lane == 3 || vehicles[i].lane == 4) {
                    num_vehicles_in_lane[vehicles[i].lane - 2]++;
                }

                if (num_vehicles_in_lane[vehicles[i].lane] > max_vehicles_in_lane_each_time) {
                    max_vehicles_in_lane_each_time = num_vehicles_in_lane[vehicles[i].lane];
                }

                num_vehicles_in_lane[vehicles[i].lane]--;
                num_vehicles_in_street--;
            }
        }

        time_passed++;
        num_vehicles_in_street = 0;

        for (int i = 0; i < 4; i++) {
            printf("Lane %d: %d vehicles\n", i + 1, num_vehicles_in_lane[i]);
        }

        printf("\n");
    }

    printf("Simulation finished!\n");
    for (int i = 0; i < num_vehicles; i++) {
        if (vehicles[i].time_left == -1) {
            printf("Leaving vehicle %d at time %d from lane %d\n",
                   vehicles[i].id, time_passed, vehicles[i].lane);
        } else {
            printf("Leaving vehicle %d at time %d from lane %d\n",
                   vehicles[i].id, vehicles[i].time_left, vehicles[i].lane);
        }
    }

    return 0;
}