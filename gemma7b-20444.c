//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: sophisticated
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#define MAX_Cars 10
#define RoadLength 100

typedef struct Car {
    int position;
    int speed;
    int direction;
} Car;

void moveCars(Car *cars) {
    for (int i = 0; i < MAX_Cars; i++) {
        switch (cars[i].direction) {
            case 0:
                cars[i].position++;
                break;
            case 1:
                cars[i].position--;
                break;
            case 2:
                cars[i].position++;
                break;
            case 3:
                cars[i].position--;
                break;
        }
    }
}

void simulateTraffic(Car *cars) {
    time_t start = time(NULL);
    while (time(NULL) - start < 10) {
        moveCars(cars);
        printf("Time: %ld, Cars: ", time(NULL) - start);
        for (int i = 0; i < MAX_Cars; i++) {
            printf("Car %d: Position %d, Speed %d, Direction %d ", i, cars[i].position, cars[i].speed, cars[i].direction);
        }
        printf("\n");
    }
}

int main() {
    Car cars[MAX_Cars];
    for (int i = 0; i < MAX_Cars; i++) {
        cars[i].position = rand() % RoadLength;
        cars[i].speed = rand() % 5;
        cars[i].direction = rand() % 4;
    }
    simulateTraffic(cars);
    return 0;
}