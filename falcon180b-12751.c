//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ROADS 10
#define NUM_CARS 100
#define MAX_SPEED 10
#define MIN_SPEED 1

int road_length[NUM_ROADS];
int car_speed[NUM_CARS];
int car_position[NUM_CARS];
int car_direction[NUM_CARS];

void init() {
    int i, j;
    for (i = 0; i < NUM_ROADS; i++) {
        road_length[i] = rand() % 100 + 1;
    }

    for (i = 0; i < NUM_CARS; i++) {
        car_speed[i] = rand() % (MAX_SPEED - MIN_SPEED + 1) + MIN_SPEED;
        car_position[i] = rand() % road_length[0];
        car_direction[i] = 1;
    }
}

void move_car(int car_id) {
    int road_id = car_position[car_id] / road_length[0];
    int position = car_position[car_id] % road_length[0];

    if (position + car_speed[car_id] > road_length[road_id]) {
        position = road_length[road_id] - car_speed[car_id];
        car_direction[car_id] = -1;
    } else if (position <= 0) {
        position = 0;
        car_direction[car_id] = 1;
    }

    car_position[car_id] = position;
}

void simulate() {
    int i;
    for (i = 0; i < NUM_CARS; i++) {
        move_car(i);
    }
}

int main() {
    srand(time(NULL));
    init();

    while (1) {
        system("clear");
        printf("Traffic Flow Simulation\n");
        printf("Press any key to continue...\n");
        getchar();

        simulate();

        int i;
        for (i = 0; i < NUM_ROADS; i++) {
            printf("Road %d: ", i);
            int j;
            for (j = 0; j < road_length[i]; j++) {
                if (j % 10 == 0) {
                    printf("-");
                } else if (j % 5 == 0) {
                    printf("+");
                } else {
                    printf(" ");
                }
            }
            printf("\n");
        }

        for (i = 0; i < NUM_CARS; i++) {
            printf("Car %d: Speed %d, Position %d\n", i, car_speed[i], car_position[i]);
        }
    }

    return 0;
}