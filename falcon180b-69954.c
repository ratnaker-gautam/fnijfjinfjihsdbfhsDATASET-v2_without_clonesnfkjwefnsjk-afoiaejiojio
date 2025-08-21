//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROADS 10
#define MAX_CARS 100
#define MAX_WAIT 5

typedef struct {
    int id;
    int road;
    int wait;
} Car;

int roads[MAX_ROADS];
Car cars[MAX_CARS];

void init() {
    for (int i = 0; i < MAX_ROADS; i++) {
        roads[i] = 0;
    }
    for (int i = 0; i < MAX_CARS; i++) {
        cars[i].id = i;
        cars[i].road = -1;
        cars[i].wait = 0;
    }
}

void car_arrives(int id, int road) {
    cars[id].road = road;
    cars[id].wait = rand() % MAX_WAIT;
}

void car_leaves(int id) {
    cars[id].road = -1;
}

void tick() {
    for (int i = 0; i < MAX_ROADS; i++) {
        if (roads[i] == 0) {
            for (int j = 0; j < MAX_CARS; j++) {
                if (cars[j].road == i && cars[j].wait > 0) {
                    cars[j].wait--;
                }
            }
        } else {
            for (int j = 0; j < MAX_CARS; j++) {
                if (cars[j].road == i && cars[j].wait == 0) {
                    printf("Car %d passes road %d\n", j, i);
                    car_leaves(j);
                }
            }
        }
    }
}

int main() {
    srand(time(NULL));
    init();
    car_arrives(0, 0);
    car_arrives(1, 1);
    car_arrives(2, 2);
    while (1) {
        tick();
    }
    return 0;
}