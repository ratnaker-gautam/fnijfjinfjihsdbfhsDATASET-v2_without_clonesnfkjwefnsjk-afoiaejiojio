//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ROWS 10
#define NUM_COLS 10
#define NUM_CARS 20
#define SPEED_LIMIT 5
#define TIME_INTERVAL 500 // in milliseconds

enum Direction {
    UP,
    DOWN,
    LEFT,
    RIGHT
};

enum CarStatus {
    FREE,
    OCCUPIED
};

struct Car {
    int row;
    int col;
    enum Direction dir;
    enum CarStatus status;
};

void initCars(struct Car cars[]) {
    for (int i = 0; i < NUM_CARS; i++) {
        cars[i].row = rand() % NUM_ROWS;
        cars[i].col = rand() % NUM_COLS;
        cars[i].dir = rand() % 4;
        cars[i].status = FREE;
    }
}

void printCar(struct Car car) {
    switch (car.dir) {
        case UP:
            printf("^");
            break;
        case DOWN:
            printf("v");
            break;
        case LEFT:
            printf("<");
            break;
        case RIGHT:
            printf(">");
            break;
    }
}

void printGrid(struct Car cars[], int numCars) {
    for (int i = 0; i < NUM_ROWS; i++) {
        for (int j = 0; j < NUM_COLS; j++) {
            if (i % 2 == 0 && j % 2 == 0) {
                printf("+----");
            } else {
                printf("+---");
            }
        }
        printf("\n");
    }
    for (int i = 0; i < numCars; i++) {
        printCar(cars[i]);
    }
}

void moveCars(struct Car cars[], int numCars) {
    for (int i = 0; i < numCars; i++) {
        if (cars[i].status == OCCUPIED) {
            switch (cars[i].dir) {
                case UP:
                    if (cars[i].row > 0 && cars[i - numCars].status == FREE) {
                        cars[i].row--;
                        cars[i - numCars].status = OCCUPIED;
                    }
                    break;
                case DOWN:
                    if (cars[i].row < NUM_ROWS - 1 && cars[i + numCars].status == FREE) {
                        cars[i].row++;
                        cars[i + numCars].status = OCCUPIED;
                    }
                    break;
                case LEFT:
                    if (cars[i].col > 0 && cars[i - 1].status == FREE) {
                        cars[i].col--;
                        cars[i - 1].status = OCCUPIED;
                    }
                    break;
                case RIGHT:
                    if (cars[i].col < NUM_COLS - 1 && cars[i + 1].status == FREE) {
                        cars[i].col++;
                        cars[i + 1].status = OCCUPIED;
                    }
                    break;
            }
        }
    }
}

int main() {
    srand(time(NULL));
    struct Car cars[NUM_CARS];
    initCars(cars);

    while (1) {
        system("clear");
        printGrid(cars, NUM_CARS);
        moveCars(cars, NUM_CARS);
        usleep(TIME_INTERVAL * 1000);
    }

    return 0;
}