//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROADS 10
#define MAX_CARS 100
#define MAX_WAIT_TIME 5
#define MAX_SPEED 10

typedef struct {
    int id;
    int speed;
    int road;
} Car;

typedef struct {
    int length;
    int waitTime;
} Road;

int main() {
    srand(time(NULL));

    Road roads[MAX_ROADS];
    Car cars[MAX_CARS];

    for (int i = 0; i < MAX_ROADS; i++) {
        roads[i].length = rand() % 100 + 1;
        roads[i].waitTime = rand() % MAX_WAIT_TIME + 1;
    }

    for (int i = 0; i < MAX_CARS; i++) {
        cars[i].id = i + 1;
        cars[i].speed = rand() % MAX_SPEED + 1;
        cars[i].road = -1;
    }

    int currentTime = 0;

    while (currentTime < 1000) {
        for (int i = 0; i < MAX_ROADS; i++) {
            if (roads[i].length > 0) {
                for (int j = 0; j < MAX_CARS; j++) {
                    if (cars[j].road == i && cars[j].speed > 0) {
                        if (currentTime - cars[j].speed >= roads[i].waitTime) {
                            cars[j].road = -1;
                            roads[i].length--;
                            printf("Car %d has passed road %d\n", j + 1, i + 1);
                        }
                    }
                }
            }
        }

        for (int i = 0; i < MAX_CARS; i++) {
            if (cars[i].road == -1) {
                int road = rand() % MAX_ROADS;
                while (roads[road].length >= MAX_ROADS || cars[i].speed > roads[road].waitTime) {
                    road = rand() % MAX_ROADS;
                }
                cars[i].road = road;
                roads[road].length++;
                printf("Car %d has entered road %d\n", i + 1, road + 1);
            }
        }

        currentTime++;
    }

    return 0;
}