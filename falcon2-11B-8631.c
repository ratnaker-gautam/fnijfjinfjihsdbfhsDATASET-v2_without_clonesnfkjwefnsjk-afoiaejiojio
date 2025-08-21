//Falcon2-11B DATASET v1.0 Category: Traffic Flow Simulation ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main(int argc, char *argv[]) {
    srand(time(NULL));
    int num_cars = 100;
    int num_lanes = 4;
    int car_length = 4;
    int car_speed = 20;
    int lane_speed = 60;
    int cars_per_lane = num_cars / num_lanes;

    int lanes[num_lanes][car_length];
    int cars[num_cars];
    int car_count = 0;

    for (int i = 0; i < num_lanes; i++) {
        for (int j = 0; j < car_length; j++) {
            lanes[i][j] = rand() % 2;
        }
    }

    for (int i = 0; i < num_cars; i++) {
        cars[i] = rand() % 2;
    }

    printf("Traffic simulation\n");
    printf("Number of cars: %d\n", num_cars);
    printf("Number of lanes: %d\n", num_lanes);
    printf("Car length: %d\n", car_length);
    printf("Car speed: %d\n", car_speed);
    printf("Lane speed: %d\n", lane_speed);
    printf("Cars per lane: %d\n\n", cars_per_lane);

    printf("Initial state:\n");
    for (int i = 0; i < num_lanes; i++) {
        for (int j = 0; j < car_length; j++) {
            if (lanes[i][j] == 1) {
                printf("%d ", cars[j]);
            } else {
                printf("  ");
            }
        }
        printf("\n");
    }

    int time_step = 1;
    while (time_step <= 100) {
        printf("Time step: %d\n", time_step);

        for (int i = 0; i < num_lanes; i++) {
            for (int j = 0; j < car_length; j++) {
                if (lanes[i][j] == 1) {
                    if (cars[j] == 1) {
                        cars[j] = 0;
                    } else {
                        cars[j] = 1;
                    }
                } else {
                    if (cars[j] == 1) {
                        cars[j] = 0;
                    } else {
                        cars[j] = 1;
                    }
                }
            }
        }

        int sum_cars = 0;
        for (int j = 0; j < car_length; j++) {
            sum_cars += cars[j];
        }

        printf("Cars per lane: ");
        for (int j = 0; j < car_length; j++) {
            if (cars[j] == 1) {
                printf("%d ", j + 1);
            }
        }
        printf("\n");

        printf("Cars in motion: %d\n\n", sum_cars);

        time_step++;
    }

    return 0;
}