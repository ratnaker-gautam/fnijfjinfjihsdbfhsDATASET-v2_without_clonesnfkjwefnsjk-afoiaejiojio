//Gemma-7B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: irregular
#include <stdlib.h>
#include <time.h>

#define MAX_CARS 5

typedef struct Car {
    char name[20];
    int x, y, speed, direction;
} Car;

Car cars[MAX_CARS];

void moveCar(Car *car) {
    switch (car->direction) {
        case 0:
            car->x++;
            break;
        case 1:
            car->y++;
            break;
        case 2:
            car->x--;
            break;
        case 3:
            car->y--;
            break;
    }
}

void simulateRace(int numCars) {
    for (int i = 0; i < numCars; i++) {
        moveCar(&cars[i]);
    }
}

int main() {
    srand(time(NULL));

    // Create and initialize cars
    for (int i = 0; i < MAX_CARS; i++) {
        strcpy(cars[i].name, "Car " + i);
        cars[i].x = rand() % 100;
        cars[i].y = rand() % 100;
        cars[i].speed = rand() % 5;
        cars[i].direction = rand() % 4;
    }

    // Simulate the race
    simulateRace(MAX_CARS);

    // Print the final positions of the cars
    for (int i = 0; i < MAX_CARS; i++) {
        printf("%s is at (%d, %d)\n", cars[i].name, cars[i].x, cars[i].y);
    }

    return 0;
}