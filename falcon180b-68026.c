//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ROWS 10
#define NUM_COLS 10
#define NUM_CARS 50

// Define the structure of a car
typedef struct {
    int row;
    int col;
    int speed;
    int dir; // 0 = up, 1 = right, 2 = down, 3 = left
} Car;

// Create an array of cars
Car cars[NUM_CARS];

// Initialize the cars
void init_cars() {
    int i;
    for (i = 0; i < NUM_CARS; i++) {
        cars[i].row = rand() % NUM_ROWS;
        cars[i].col = rand() % NUM_COLS;
        cars[i].speed = rand() % 5 + 1;
        cars[i].dir = rand() % 4;
    }
}

// Print the current state of the cars
void print_cars() {
    int i;
    for (i = 0; i < NUM_CARS; i++) {
        printf("Car %d is at (%d, %d) going %d mph in direction %d\n",
               i+1, cars[i].row, cars[i].col, cars[i].speed, cars[i].dir);
    }
}

// Move the cars
void move_cars() {
    int i;
    for (i = 0; i < NUM_CARS; i++) {
        int row = cars[i].row;
        int col = cars[i].col;
        int speed = cars[i].speed;
        int dir = cars[i].dir;

        // Check if the car is at an intersection
        if (row % 2 == 0 && col % 2 == 0) {
            // Slow down at intersections
            speed = speed / 2;
        }

        // Move the car
        switch (dir) {
            case 0:
                row--;
                break;
            case 1:
                col++;
                break;
            case 2:
                row++;
                break;
            case 3:
                col--;
                break;
        }

        // Check for collisions
        if (row < 0 || row >= NUM_ROWS || col < 0 || col >= NUM_COLS) {
            printf("Car %d crashed!\n", i+1);
            exit(0);
        }

        // Update the car's position
        cars[i].row = row;
        cars[i].col = col;
    }
}

// Main function
int main() {
    srand(time(NULL));
    init_cars();
    int i;
    for (i = 0; i < 100; i++) {
        print_cars();
        move_cars();
    }
    return 0;
}