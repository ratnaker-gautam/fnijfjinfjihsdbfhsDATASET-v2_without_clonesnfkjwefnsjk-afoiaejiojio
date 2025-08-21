//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: excited
#include <stdio.h>
#include <stdlib.h>

#define MAX_CARS 10

typedef struct Car {
    int position;
    int direction;
    int speed;
} Car;

Car cars[MAX_CARS];

void moveCars() {
    for (int i = 0; i < MAX_CARS; i++) {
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

void printCars() {
    for (int i = 0; i < MAX_CARS; i++) {
        printf("Car %d: position %d, direction %d, speed %d\n", i, cars[i].position, cars[i].direction, cars[i].speed);
    }
}

int main() {
    for (int i = 0; i < MAX_CARS; i++) {
        cars[i].position = i;
        cars[i].direction = rand() % 4;
        cars[i].speed = rand() % 5 + 1;
    }

    moveCars();
    printCars();

    return 0;
}