//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 10
#define COLS 20
#define NUM_CARS 50

// Define the structure for a car
typedef struct {
    int row;
    int col;
    int speed;
    int direction;
} Car;

// Initialize the cars randomly on the grid
void initCars(Car cars[NUM_CARS]) {
    srand(time(NULL));
    for (int i = 0; i < NUM_CARS; i++) {
        cars[i].row = rand() % ROWS;
        cars[i].col = rand() % COLS;
        cars[i].speed = rand() % 5 + 1;
        cars[i].direction = rand() % 2;
    }
}

// Print the current state of the grid
void printGrid(Car cars[NUM_CARS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (i == cars[0].row && j == cars[0].col) {
                printf("C");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

// Move the cars forward based on their speed and direction
void moveCars(Car cars[NUM_CARS]) {
    for (int i = 0; i < NUM_CARS; i++) {
        if (cars[i].direction == 0) {
            cars[i].row--;
        } else {
            cars[i].row++;
        }
        cars[i].col += cars[i].speed;
        if (cars[i].row < 0 || cars[i].row >= ROWS || cars[i].col < 0 || cars[i].col >= COLS) {
            cars[i].direction =!cars[i].direction;
        }
    }
}

// Check for collisions between cars
int checkCollisions(Car cars[NUM_CARS]) {
    for (int i = 1; i < NUM_CARS; i++) {
        if (cars[i].row == cars[0].row && cars[i].col == cars[0].col) {
            return 1;
        }
    }
    return 0;
}

int main() {
    Car cars[NUM_CARS];
    initCars(cars);

    int gameOver = 0;

    while (!gameOver) {
        system("clear");
        printGrid(cars);
        moveCars(cars);
        if (checkCollisions(cars)) {
            gameOver = 1;
        }
    }

    return 0;
}