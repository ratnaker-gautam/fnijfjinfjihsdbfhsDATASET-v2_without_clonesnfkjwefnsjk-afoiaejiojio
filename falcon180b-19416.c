//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROADS 10
#define MAX_CARS 100
#define MAX_WAIT 5

int roads[MAX_ROADS];
int cars[MAX_CARS];
int wait[MAX_CARS];
int countCars[MAX_ROADS];

void init() {
    for (int i = 0; i < MAX_ROADS; i++) {
        roads[i] = 0;
        countCars[i] = 0;
    }
    for (int i = 0; i < MAX_CARS; i++) {
        cars[i] = i;
        wait[i] = 0;
    }
}

void carArrives(int road) {
    int car = cars[countCars[road]];
    countCars[road]++;
    wait[car] = 0;
    printf("Car %d arrives at road %d\n", car, road);
}

void carLeaves(int road) {
    int car = cars[--countCars[road]];
    printf("Car %d leaves road %d\n", car, road);
}

void printCars() {
    for (int i = 0; i < MAX_ROADS; i++) {
        printf("Road %d: ", i);
        for (int j = 0; j < countCars[i]; j++) {
            printf("%d ", cars[i * MAX_CARS + j]);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    init();
    int road = rand() % MAX_ROADS;
    int car = rand() % MAX_CARS;
    carArrives(road);
    int time = 0;
    while (time < MAX_WAIT) {
        carArrives(road);
        time++;
    }
    while (1) {
        printCars();
        int road = rand() % MAX_ROADS;
        int car = rand() % MAX_CARS;
        carArrives(road);
        carLeaves(road);
        int time = 0;
        while (time < MAX_WAIT) {
            carArrives(road);
            time++;
        }
    }
    return 0;
}