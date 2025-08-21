//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROADS 100
#define MAX_CARS 1000
#define MAX_TIME 1000

typedef struct {
    int x;
    int y;
    int speed;
    int direction;
} Car;

typedef struct {
    int startX;
    int startY;
    int endX;
    int endY;
    int length;
    int capacity;
} Road;

int main() {
    srand(time(NULL));

    Road roads[MAX_ROADS];
    Car cars[MAX_CARS];

    int numRoads = 0;
    int numCars = 0;

    // Create roads
    for (int i = 0; i < MAX_ROADS; i++) {
        roads[i].startX = rand() % 100;
        roads[i].startY = rand() % 100;
        roads[i].endX = rand() % 100;
        roads[i].endY = rand() % 100;
        roads[i].length = abs(roads[i].startX - roads[i].endX) + abs(roads[i].startY - roads[i].endY);
        roads[i].capacity = roads[i].length * 10;
        numRoads++;
    }

    // Create cars
    for (int i = 0; i < MAX_CARS; i++) {
        cars[i].x = rand() % 100;
        cars[i].y = rand() % 100;
        cars[i].speed = rand() % 10 + 1;
        cars[i].direction = rand() % 4;
        numCars++;
    }

    // Simulate traffic flow
    int time = 0;
    while (time < MAX_TIME) {
        printf("Time: %d\n", time);
        for (int i = 0; i < numRoads; i++) {
            int carsOnRoad = 0;
            for (int j = 0; j < numCars; j++) {
                if (cars[j].x >= roads[i].startX && cars[j].x <= roads[i].endX &&
                    cars[j].y >= roads[i].startY && cars[j].y <= roads[i].endY) {
                    carsOnRoad++;
                }
            }
            printf("Road %d has %d cars\n", i, carsOnRoad);
        }
        time++;
    }

    return 0;
}