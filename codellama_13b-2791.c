//Code Llama-13B DATASET v1.0 Category: Traffic Flow Simulation ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_VEHICLES 1000
#define MAX_LANES 10
#define MAX_WAIT_TIME 300

struct vehicle {
    int id;
    int lane;
    int speed;
    int wait_time;
};

void print_vehicle(struct vehicle* v) {
    printf("Vehicle %d: lane %d, speed %d, wait time %d\n", v->id, v->lane, v->speed, v->wait_time);
}

int main() {
    srand(time(NULL));

    struct vehicle vehicles[MAX_VEHICLES];
    int num_vehicles = 0;

    for (int i = 0; i < MAX_VEHICLES; i++) {
        vehicles[i].id = i;
        vehicles[i].lane = rand() % MAX_LANES;
        vehicles[i].speed = rand() % 50 + 1;
        vehicles[i].wait_time = 0;
    }

    int current_lane = 0;
    int current_speed = 0;
    int total_wait_time = 0;

    while (1) {
        for (int i = 0; i < num_vehicles; i++) {
            if (vehicles[i].lane == current_lane && vehicles[i].speed > current_speed) {
                current_speed = vehicles[i].speed;
            }
        }

        for (int i = 0; i < num_vehicles; i++) {
            if (vehicles[i].lane == current_lane) {
                vehicles[i].speed -= current_speed;
                if (vehicles[i].speed <= 0) {
                    vehicles[i].speed = 0;
                    vehicles[i].wait_time += MAX_WAIT_TIME;
                }
            }
        }

        current_lane = (current_lane + 1) % MAX_LANES;
        current_speed = 0;

        total_wait_time += MAX_WAIT_TIME;

        if (total_wait_time >= 3600) {
            break;
        }
    }

    for (int i = 0; i < num_vehicles; i++) {
        print_vehicle(&vehicles[i]);
    }

    return 0;
}