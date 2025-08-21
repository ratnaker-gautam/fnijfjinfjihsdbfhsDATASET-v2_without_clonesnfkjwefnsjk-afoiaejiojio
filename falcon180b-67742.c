//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROADS 10
#define MAX_CARS 100
#define MAX_DELAY 5

typedef struct {
    int id;
    int road;
    int position;
    int delay;
} Car;

int roads[MAX_ROADS];
Car cars[MAX_CARS];

void init() {
    int i, j;

    for (i = 0; i < MAX_ROADS; i++) {
        roads[i] = 0;
    }

    for (i = 0; i < MAX_CARS; i++) {
        cars[i].id = i;
        cars[i].road = -1;
        cars[i].position = 0;
        cars[i].delay = rand() % MAX_DELAY;
    }
}

void moveCars() {
    int i, j;

    for (i = 0; i < MAX_CARS; i++) {
        if (cars[i].road!= -1) {
            roads[cars[i].road]++;
            cars[i].position++;

            if (cars[i].position >= roads[cars[i].road]) {
                roads[cars[i].road]--;
                cars[i].road = -1;
                cars[i].position = 0;
            }
        } else {
            int road = rand() % MAX_ROADS;

            if (roads[road] < MAX_ROADS) {
                cars[i].road = road;
                roads[road]++;
            }
        }

        printf("Car %d is at position %d on road %d\n", cars[i].id, cars[i].position, cars[i].road);
    }
}

int main() {
    srand(time(NULL));
    init();

    while (1) {
        moveCars();
        sleep(1);
    }

    return 0;
}