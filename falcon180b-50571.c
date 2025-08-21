//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROADS 10
#define MAX_CARS 100
#define MAX_WAIT_TIME 10

typedef struct {
    int roadId;
    int speed;
    int waitTime;
} Car;

int roads[MAX_ROADS];
int carCount[MAX_ROADS] = {0};
Car cars[MAX_CARS];

void initRoads() {
    for (int i = 0; i < MAX_ROADS; i++) {
        roads[i] = rand() % 101;
    }
}

void initCars() {
    for (int i = 0; i < MAX_CARS; i++) {
        cars[i].roadId = rand() % MAX_ROADS;
        cars[i].speed = rand() % 101;
        cars[i].waitTime = rand() % MAX_WAIT_TIME;
    }
}

void moveCars() {
    for (int i = 0; i < MAX_CARS; i++) {
        int roadId = cars[i].roadId;
        int speed = cars[i].speed;
        int waitTime = cars[i].waitTime;

        if (speed == 0) {
            waitTime--;
        } else {
            int distanceTraveled = speed * waitTime;
            if (distanceTraveled >= roads[roadId]) {
                carCount[roadId]--;
                carCount[roadId + 1]++;
            } else {
                roads[roadId] += distanceTraveled;
            }
        }

        if (waitTime <= 0) {
            carCount[roadId]--;
            carCount[roadId + 1]++;
        }

        cars[i].roadId = roadId + 1;
        cars[i].waitTime = rand() % MAX_WAIT_TIME;
    }
}

int main() {
    srand(time(NULL));

    initRoads();
    initCars();

    while (1) {
        system("clear");
        printf("Traffic Flow Simulation\n");
        for (int i = 0; i < MAX_ROADS; i++) {
            printf("%d cars on road %d\n", carCount[i], i);
        }
        moveCars();
        printf("\n");
        sleep(1);
    }

    return 0;
}