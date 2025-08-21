//Falcon2-11B DATASET v1.0 Category: Traffic Flow Simulation ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROWS 10
#define MAX_COLUMNS 10
#define MAX_CARS 100
#define CAR_VELOCITY 10
#define CAR_MIN_SPEED 1
#define CAR_MAX_SPEED 50

typedef struct {
    int row;
    int column;
    int speed;
} Car;

typedef struct {
    int rows;
    int columns;
    int cars;
    int maxSpeed;
    int minSpeed;
} Simulation;

void initializeSimulation(Simulation *simulation) {
    simulation->rows = MAX_ROWS;
    simulation->columns = MAX_COLUMNS;
    simulation->cars = MAX_CARS;
    simulation->maxSpeed = CAR_MAX_SPEED;
    simulation->minSpeed = CAR_MIN_SPEED;
}

void initializeCars(Simulation *simulation, Car *cars, int numCars) {
    for (int i = 0; i < numCars; i++) {
        cars[i].row = rand() % simulation->rows;
        cars[i].column = rand() % simulation->columns;
        cars[i].speed = (rand() % (CAR_MAX_SPEED - CAR_MIN_SPEED)) + CAR_MIN_SPEED;
    }
}

void updateCars(Simulation *simulation, Car *cars, int numCars, int numSteps) {
    for (int i = 0; i < numCars; i++) {
        int nextRow = cars[i].row;
        int nextColumn = cars[i].column;
        int nextSpeed = cars[i].speed;

        if (nextRow < 0 || nextRow >= simulation->rows || nextColumn < 0 || nextColumn >= simulation->columns) {
            nextRow = cars[i].row;
            nextColumn = cars[i].column;
            nextSpeed = cars[i].speed;
        } else if (nextRow == cars[i].row && nextColumn == cars[i].column) {
            nextSpeed = CAR_MAX_SPEED;
        } else {
            int distance = (nextRow - cars[i].row) * (nextRow - cars[i].row) + (nextColumn - cars[i].column) * (nextColumn - cars[i].column);
            nextSpeed = (distance / (CAR_VELOCITY * CAR_VELOCITY)) * cars[i].speed;
        }

        cars[i].row = nextRow;
        cars[i].column = nextColumn;
        cars[i].speed = nextSpeed;
    }

    for (int j = 0; j < numSteps; j++) {
        for (int i = 0; i < numCars; i++) {
            if (cars[i].speed > CAR_MAX_SPEED) {
                cars[i].speed = CAR_MAX_SPEED;
            } else if (cars[i].speed < CAR_MIN_SPEED) {
                cars[i].speed = CAR_MIN_SPEED;
            }

            if (cars[i].speed > simulation->maxSpeed) {
                cars[i].speed = simulation->maxSpeed;
            }

            int nextRow = cars[i].row;
            int nextColumn = cars[i].column;
            int nextSpeed = cars[i].speed;

            if (nextRow < 0 || nextRow >= simulation->rows || nextColumn < 0 || nextColumn >= simulation->columns) {
                nextRow = cars[i].row;
                nextColumn = cars[i].column;
                nextSpeed = cars[i].speed;
            } else if (nextRow == cars[i].row && nextColumn == cars[i].column) {
                nextSpeed = CAR_MAX_SPEED;
            } else {
                int distance = (nextRow - cars[i].row) * (nextRow - cars[i].row) + (nextColumn - cars[i].column) * (nextColumn - cars[i].column);
                nextSpeed = (distance / (CAR_VELOCITY * CAR_VELOCITY)) * cars[i].speed;
            }

            cars[i].row = nextRow;
            cars[i].column = nextColumn;
            cars[i].speed = nextSpeed;
        }
    }
}

void printSimulation(Simulation *simulation, Car *cars, int numCars) {
    printf("Simulation:\n");
    printf("Rows: %d\n", simulation->rows);
    printf("Columns: %d\n", simulation->columns);
    printf("Cars: %d\n", simulation->cars);
    printf("Max Speed: %d\n", simulation->maxSpeed);
    printf("Min Speed: %d\n\n", simulation->minSpeed);

    printf("Cars:\n");
    for (int i = 0; i < numCars; i++) {
        printf("Row: %d, Column: %d, Speed: %d\n", cars[i].row, cars[i].column, cars[i].speed);
    }
}

int main() {
    Simulation simulation;
    initializeSimulation(&simulation);

    Car cars[MAX_CARS];
    initializeCars(&simulation, cars, MAX_CARS);

    int numCars = MAX_CARS;

    int numSteps = 1000;

    while (numSteps--) {
        updateCars(&simulation, cars, numCars, numSteps);
    }

    printSimulation(&simulation, cars, numCars);

    return 0;
}