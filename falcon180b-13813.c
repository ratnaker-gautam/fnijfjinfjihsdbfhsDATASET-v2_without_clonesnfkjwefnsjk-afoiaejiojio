//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ROADS 5
#define NUM_LANES 3
#define MAX_CARS 100
#define SPEED_LIMIT 50
#define RED_LIGHT_DURATION 30
#define GREEN_LIGHT_DURATION 60
#define YELLOW_LIGHT_DURATION 10

typedef struct {
    int id;
    int road;
    int lane;
    int speed;
    int direction;
} Car;

Car cars[MAX_CARS];

void initCars() {
    int i;
    for (i = 0; i < MAX_CARS; i++) {
        cars[i].id = i;
        cars[i].road = rand() % NUM_ROADS;
        cars[i].lane = rand() % NUM_LANES;
        cars[i].speed = 0;
        cars[i].direction = 1; // 1 for forward, -1 for backward
    }
}

void printCars() {
    int i;
    for (i = 0; i < MAX_CARS; i++) {
        printf("Car %d: road %d, lane %d, speed %d, direction %d\n", i, cars[i].road, cars[i].lane, cars[i].speed, cars[i].direction);
    }
}

void moveCars() {
    int i;
    for (i = 0; i < MAX_CARS; i++) {
        if (cars[i].speed < SPEED_LIMIT) {
            cars[i].speed++;
        } else if (cars[i].direction == 1) {
            if (cars[i].lane > 0) {
                cars[i].lane--;
            } else {
                cars[i].direction = -1;
            }
        } else if (cars[i].direction == -1) {
            if (cars[i].lane < NUM_LANES - 1) {
                cars[i].lane++;
            } else {
                cars[i].direction = 1;
            }
        }
    }
}

void changeLights(int road) {
    int i;
    for (i = 0; i < NUM_LANES; i++) {
        if (road == 0) {
            printf("Lights on road 0 changed: lane %d is now red\n", i);
        } else if (road == 1) {
            printf("Lights on road 1 changed: lane %d is now red\n", i);
        } else if (road == 2) {
            printf("Lights on road 2 changed: lane %d is now red\n", i);
        } else if (road == 3) {
            printf("Lights on road 3 changed: lane %d is now red\n", i);
        } else if (road == 4) {
            printf("Lights on road 4 changed: lane %d is now red\n", i);
        }
    }
}

int main() {
    srand(time(NULL));
    initCars();
    int i;
    for (i = 0; i < 100; i++) {
        printf("Cars moving...\n");
        moveCars();
        printf("Cars stopped for red light on road %d\n", rand() % NUM_ROADS);
        changeLights(rand() % NUM_ROADS);
        printf("Cars moving again...\n");
        moveCars();
    }
    return 0;
}