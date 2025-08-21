//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ROADS 10
#define NUM_CARS 50
#define MAX_WAIT_TIME 10
#define SPEED_LIMIT 50

typedef struct {
    int roadId;
    int direction;
    int speed;
    struct Car *next;
} Car;

typedef struct {
    int id;
    int speed;
    int roadId;
    int direction;
    struct Car *next;
} Road;

void initRoads(Road *roads) {
    for (int i = 0; i < NUM_ROADS; i++) {
        roads[i].id = i;
        roads[i].speed = SPEED_LIMIT;
        roads[i].next = NULL;
    }
}

void addCar(Car **cars, int roadId, int direction) {
    Car *car = (Car *)malloc(sizeof(Car));
    car->roadId = roadId;
    car->direction = direction;
    car->speed = 0;
    car->next = NULL;

    if (*cars == NULL) {
        *cars = car;
    } else {
        Car *temp = *cars;
        while (temp->next!= NULL) {
            temp = temp->next;
        }
        temp->next = car;
    }
}

void moveCars(Car **cars, Road *roads) {
    Car *temp = *cars;
    while (temp!= NULL) {
        Road *road = roads + temp->roadId;
        if (road->speed > temp->speed) {
            temp->speed += 1;
        } else {
            temp->speed = road->speed;
        }
        temp = temp->next;
    }
}

void printCars(Car *cars) {
    while (cars!= NULL) {
        printf("Car on Road %d going %s, Speed: %d\n", cars->roadId, (cars->direction == 1)? "North" : "South", cars->speed);
        cars = cars->next;
    }
}

int main() {
    srand(time(NULL));

    Road roads[NUM_ROADS];
    initRoads(roads);

    Car *cars = NULL;
    for (int i = 0; i < NUM_CARS; i++) {
        int roadId = rand() % NUM_ROADS;
        int direction = rand() % 2;
        addCar(&cars, roadId, direction);
    }

    while (1) {
        system("clear");
        printf("Traffic Flow Simulation\n");
        printf("Press q to quit\n");

        moveCars(&cars, roads);
        printCars(cars);

        char c = getchar();
        if (c == 'q' || c == 'Q') {
            break;
        }
    }

    return 0;
}