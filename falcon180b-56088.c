//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: visionary
#include <stdio.h>
#include <stdlib.h>

#define MAX_ROADS 10
#define MAX_CARS 100
#define MAX_TIME 1000

struct Road {
    int capacity;
    int traffic;
};

struct Car {
    int id;
    int position;
    int travelTime;
};

void initRoads(struct Road *roads) {
    for (int i = 0; i < MAX_ROADS; i++) {
        roads[i].capacity = rand() % 100 + 1;
        roads[i].traffic = 0;
    }
}

void initCars(struct Car *cars, int numCars) {
    for (int i = 0; i < numCars; i++) {
        cars[i].id = i + 1;
        cars[i].position = 0;
        cars[i].travelTime = rand() % MAX_TIME + 1;
    }
}

void moveCars(struct Road *roads, struct Car *cars, int numCars) {
    for (int i = 0; i < numCars; i++) {
        int roadId = cars[i].position;
        if (roads[roadId].traffic + cars[i].travelTime <= roads[roadId].capacity) {
            roads[roadId].traffic += cars[i].travelTime;
            cars[i].position++;
            if (cars[i].position == MAX_ROADS) {
                printf("Car %d reached destination\n", cars[i].id);
                exit(0);
            }
        } else {
            printf("Car %d stopped at road %d\n", cars[i].id, roadId);
        }
    }
}

int main() {
    srand(time(NULL));
    struct Road roads[MAX_ROADS];
    initRoads(roads);

    int numCars;
    printf("Enter number of cars: ");
    scanf("%d", &numCars);

    struct Car cars[MAX_CARS];
    initCars(cars, numCars);

    while (1) {
        moveCars(roads, cars, numCars);
    }

    return 0;
}