//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ROADS 4
#define NUM_CARS 10
#define MAX_WAIT_TIME 5

typedef struct {
    int id;
    int road;
    int wait_time;
    int direction;
} Car;

Car cars[NUM_CARS];

void init() {
    int i;
    srand(time(0));
    for (i = 0; i < NUM_CARS; i++) {
        cars[i].id = i + 1;
        cars[i].road = rand() % NUM_ROADS;
        cars[i].wait_time = rand() % MAX_WAIT_TIME + 1;
        cars[i].direction = rand() % 2;
    }
}

void print_cars() {
    int i;
    for (i = 0; i < NUM_CARS; i++) {
        printf("Car %d is on road %d waiting for %d seconds and going %s\n",
               cars[i].id, cars[i].road, cars[i].wait_time,
               cars[i].direction? "left" : "right");
    }
}

void move_cars() {
    int i;
    for (i = 0; i < NUM_CARS; i++) {
        cars[i].wait_time--;
        if (cars[i].wait_time == 0) {
            if (cars[i].direction) {
                printf("Car %d is turning left at intersection\n", cars[i].id);
            } else {
                printf("Car %d is turning right at intersection\n", cars[i].id);
            }
        }
    }
}

int main() {
    init();
    int i;
    for (i = 0; i < 10; i++) {
        print_cars();
        move_cars();
        printf("\n");
    }
    return 0;
}