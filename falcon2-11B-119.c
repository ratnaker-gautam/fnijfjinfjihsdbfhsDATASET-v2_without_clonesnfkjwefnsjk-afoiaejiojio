//Falcon2-11B DATASET v1.0 Category: Traffic Flow Simulation ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define NUM_CARS 10
#define NUM_LANES 3
#define MAX_SPEED 50

typedef struct {
    int lane;
    int speed;
    int destination;
} Car;

Car cars[NUM_CARS];
int lanes[NUM_LANES][MAX_SPEED];
int cars_in_lane[NUM_LANES];
int total_cars;

void initialize_lanes() {
    for (int i = 0; i < NUM_LANES; i++) {
        for (int j = 0; j < MAX_SPEED; j++) {
            lanes[i][j] = 0;
        }
    }
}

void initialize_cars() {
    for (int i = 0; i < NUM_CARS; i++) {
        cars[i].lane = rand() % NUM_LANES;
        cars[i].speed = rand() % MAX_SPEED;
        cars[i].destination = rand() % NUM_LANES;
    }
}

void update_lanes() {
    for (int i = 0; i < NUM_LANES; i++) {
        for (int j = 0; j < MAX_SPEED; j++) {
            if (lanes[i][j] < NUM_CARS) {
                lanes[i][j]++;
            }
        }
    }
}

void update_cars() {
    for (int i = 0; i < NUM_CARS; i++) {
        cars[i].speed += 1;
        if (cars[i].speed > MAX_SPEED) {
            cars[i].speed = MAX_SPEED;
        }
        if (cars[i].lane == cars[i].destination) {
            cars[i].destination = rand() % NUM_LANES;
            cars[i].speed = rand() % MAX_SPEED;
        }
    }
}

void print_status() {
    printf("Lane 0: ");
    for (int j = 0; j < MAX_SPEED; j++) {
        printf("%d ", lanes[0][j]);
    }
    printf("\nLane 1: ");
    for (int j = 0; j < MAX_SPEED; j++) {
        printf("%d ", lanes[1][j]);
    }
    printf("\nLane 2: ");
    for (int j = 0; j < MAX_SPEED; j++) {
        printf("%d ", lanes[2][j]);
    }
    printf("\n");

    for (int i = 0; i < NUM_CARS; i++) {
        printf("Car %d: Lane %d, Speed %d, Destination %d\n", i + 1, cars[i].lane, cars[i].speed, cars[i].destination);
    }
}

int main() {
    initialize_lanes();
    initialize_cars();

    for (int i = 0; i < 10000; i++) {
        update_lanes();
        update_cars();
        print_status();
    }

    return 0;
}