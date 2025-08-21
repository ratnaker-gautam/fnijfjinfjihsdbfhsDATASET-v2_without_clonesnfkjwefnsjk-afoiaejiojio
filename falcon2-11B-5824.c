//Falcon2-11B DATASET v1.0 Category: Traffic Flow Simulation ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    int num_cars = 100;
    int num_lanes = 4;
    int num_blocks = 10;
    int max_speed = 60;

    int cars[num_cars];
    int lanes[num_lanes];
    int blocks[num_blocks];

    for (int i = 0; i < num_cars; i++) {
        cars[i] = rand() % num_lanes;
    }

    for (int i = 0; i < num_lanes; i++) {
        lanes[i] = rand() % num_blocks;
    }

    for (int i = 0; i < num_blocks; i++) {
        blocks[i] = rand() % num_cars;
    }

    int num_blocks_left = num_blocks;
    int num_cars_left = num_cars;

    while (num_cars_left > 0 || num_blocks_left > 0) {
        for (int i = 0; i < num_cars; i++) {
            int car_index = cars[i];
            int lane_index = lanes[car_index];
            int block_index = blocks[lane_index];

            if (block_index == i) {
                car_index = (car_index + 1) % num_lanes;
                lanes[car_index] = (lanes[car_index] + 1) % num_blocks;
                blocks[lanes[car_index]] = (blocks[lanes[car_index]] + 1) % num_cars;
            }

            int speed = max_speed;

            if (car_index == 0) {
                speed = (speed - 10) % max_speed;
            } else if (car_index == num_lanes - 1) {
                speed = (speed + 10) % max_speed;
            }

            printf("%d: %d - %d - %d\n", i + 1, car_index, lane_index, speed);
        }

        num_blocks_left--;
        num_cars_left--;
    }

    return 0;
}