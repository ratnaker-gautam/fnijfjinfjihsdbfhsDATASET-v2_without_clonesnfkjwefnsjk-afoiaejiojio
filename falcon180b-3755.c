//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ROWS 10
#define NUM_COLS 10
#define NUM_CARS 20
#define MAX_SPEED 10
#define MIN_SPEED 1

// Define the structure of a car
typedef struct {
    int row;
    int col;
    int speed;
    int direction;
} Car;

// Initialize the cars
void initCars(Car cars[]) {
    int i;
    for (i = 0; i < NUM_CARS; i++) {
        cars[i].row = rand() % NUM_ROWS;
        cars[i].col = rand() % NUM_COLS;
        cars[i].speed = rand() % (MAX_SPEED - MIN_SPEED + 1) + MIN_SPEED;
        cars[i].direction = rand() % 2;
    }
}

// Print the cars
void printCars(Car cars[]) {
    int i;
    for (i = 0; i < NUM_CARS; i++) {
        printf("Car %d: (%d,%d) Speed: %d Direction: %d\n", i, cars[i].row, cars[i].col, cars[i].speed, cars[i].direction);
    }
}

// Move the cars
void moveCars(Car cars[]) {
    int i;
    for (i = 0; i < NUM_CARS; i++) {
        if (cars[i].direction == 0) { // Moving up
            if (cars[i].row > 0 && cars[i].speed > 0) {
                cars[i].row--;
            } else {
                cars[i].direction = 1;
            }
        } else { // Moving right
            if (cars[i].col < NUM_COLS - 1 && cars[i].speed > 0) {
                cars[i].col++;
            } else {
                cars[i].direction = 0;
            }
        }
    }
}

// Check for collisions
void checkCollisions(Car cars[]) {
    int i, j;
    for (i = 0; i < NUM_CARS; i++) {
        for (j = i + 1; j < NUM_CARS; j++) {
            if (cars[i].row == cars[j].row && cars[i].col == cars[j].col) {
                printf("Collision between car %d and car %d\n", i, j);
            }
        }
    }
}

// Main function
int main() {
    srand(time(NULL));
    Car cars[NUM_CARS];
    initCars(cars);
    int i;
    for (i = 0; i < 1000; i++) {
        moveCars(cars);
        checkCollisions(cars);
    }
    return 0;
}