//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ROADS 5
#define NUM_CARS 10
#define MAX_WAIT_TIME 5
#define MIN_SPEED 1
#define MAX_SPEED 10

typedef struct {
    int id;
    int road;
    int speed;
    int wait_time;
} Car;

int roads[NUM_ROADS];
Car cars[NUM_CARS];

void initialize() {
    srand(time(NULL));
    for (int i = 0; i < NUM_ROADS; i++) {
        roads[i] = rand() % 101;
    }
    for (int i = 0; i < NUM_CARS; i++) {
        cars[i].id = i + 1;
        cars[i].road = rand() % NUM_ROADS;
        cars[i].speed = MIN_SPEED + rand() % (MAX_SPEED - MIN_SPEED);
        cars[i].wait_time = rand() % MAX_WAIT_TIME;
    }
}

void print_cars() {
    for (int i = 0; i < NUM_CARS; i++) {
        printf("Car %d is on road %d with speed %d and wait time %d\n", cars[i].id, cars[i].road, cars[i].speed, cars[i].wait_time);
    }
}

int main() {
    initialize();
    print_cars();

    while (1) {
        for (int i = 0; i < NUM_CARS; i++) {
            int road = cars[i].road;
            int speed = cars[i].speed;
            int wait_time = cars[i].wait_time;

            if (roads[road] > speed) {
                roads[road] -= speed;
                printf("Car %d moved on road %d\n", cars[i].id, road);
            } else {
                printf("Car %d is waiting on road %d\n", cars[i].id, road);
                wait_time--;
                if (wait_time == 0) {
                    printf("Car %d is frustrated and leaves the road\n", cars[i].id);
                    cars[i].road = -1;
                }
            }

            if (wait_time == 0) {
                cars[i].wait_time = rand() % MAX_WAIT_TIME;
            }

            if (roads[road] == 0) {
                printf("Road %d is clear\n", road);
            }
        }
    }

    return 0;
}