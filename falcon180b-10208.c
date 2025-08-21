//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ROWS 10
#define NUM_COLS 10
#define NUM_CARS 100

// Define the data structure for each car
typedef struct {
    int row;
    int col;
    int speed;
    int direction;
} Car;

// Initialize the cars randomly on the grid
void initCars(Car *cars) {
    srand(time(NULL));
    for (int i = 0; i < NUM_CARS; i++) {
        cars[i].row = rand() % NUM_ROWS;
        cars[i].col = rand() % NUM_COLS;
        cars[i].speed = rand() % 3 + 1;
        cars[i].direction = rand() % 2;
    }
}

// Move the cars forward one step
void moveCars(Car *cars) {
    for (int i = 0; i < NUM_CARS; i++) {
        if (cars[i].direction == 0) {
            if (cars[i].row < NUM_ROWS - 1 && cars[i].speed > 0) {
                cars[i].row++;
            } else if (cars[i].speed < 0) {
                cars[i].row--;
            }
        } else {
            if (cars[i].col < NUM_COLS - 1 && cars[i].speed > 0) {
                cars[i].col++;
            } else if (cars[i].speed < 0) {
                cars[i].col--;
            }
        }
    }
}

// Print the current state of the grid
void printGrid(Car *cars) {
    for (int i = 0; i < NUM_ROWS; i++) {
        for (int j = 0; j < NUM_COLS; j++) {
            if (i == cars[0].row && j == cars[0].col) {
                printf("C");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

// Check for collisions between cars
int checkCollisions(Car *cars) {
    for (int i = 0; i < NUM_CARS - 1; i++) {
        for (int j = i + 1; j < NUM_CARS; j++) {
            if (cars[i].row == cars[j].row && cars[i].col == cars[j].col) {
                return 1;
            }
        }
    }
    return 0;
}

// Main function to run the simulation
int main() {
    Car cars[NUM_CARS];
    initCars(cars);

    while (1) {
        system("clear");
        printGrid(cars);
        moveCars(cars);

        int collision = checkCollisions(cars);
        if (collision) {
            printf("Collision detected! Exiting simulation...\n");
            break;
        }
    }

    return 0;
}