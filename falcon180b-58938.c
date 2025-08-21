//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROADS 1000
#define MAX_CARS 1000
#define MAX_WAIT_TIME 10

typedef struct {
    int id;
    int roadId;
    int speed;
    int direction;
    int waitTime;
} Car;

typedef struct {
    int id;
    int length;
    int capacity;
} Road;

int main(int argc, char *argv[]) {
    srand(time(NULL));

    Road roads[MAX_ROADS];
    Car cars[MAX_CARS];

    int numRoads = 0;
    int numCars = 0;

    for (int i = 0; i < MAX_ROADS; i++) {
        roads[i].id = i;
        roads[i].length = rand() % 100 + 1;
        roads[i].capacity = rand() % 100 + 1;
        numRoads++;
    }

    for (int i = 0; i < MAX_CARS; i++) {
        cars[i].id = i;
        cars[i].roadId = -1;
        cars[i].speed = rand() % 10 + 1;
        cars[i].direction = rand() % 2? 1 : -1;
        cars[i].waitTime = 0;
        numCars++;
    }

    int currentTime = 0;

    while (currentTime < 1000) {
        for (int i = 0; i < numCars; i++) {
            if (cars[i].roadId!= -1 && cars[i].waitTime == 0) {
                int distance = cars[i].speed * cars[i].direction;
                if (distance > 0) {
                    roads[cars[i].roadId].capacity -= distance;
                } else {
                    roads[cars[i].roadId].capacity += distance;
                }

                cars[i].roadId = -1;
            } else if (cars[i].roadId!= -1) {
                cars[i].waitTime++;
                if (cars[i].waitTime >= MAX_WAIT_TIME) {
                    printf("Car %d has been waiting for too long and has left the road.\n", cars[i].id);
                    cars[i].roadId = -1;
                }
            } else {
                int foundRoad = 0;
                for (int j = 0; j < numRoads; j++) {
                    if (roads[j].capacity > 0) {
                        cars[i].roadId = j;
                        roads[j].capacity--;
                        foundRoad = 1;
                        break;
                    }
                }

                if (!foundRoad) {
                    printf("Car %d could not find a road to enter.\n", cars[i].id);
                }
            }
        }

        currentTime++;
    }

    return 0;
}