//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 10
#define COLS 20
#define SPEED 2

// Define the road
int road[ROWS][COLS] = {0};

// Define the cars
struct car {
    int row, col;
    int speed;
    int dir;
};

// Initialize the cars
void initCars() {
    srand(time(NULL));
    int numCars = rand() % 5 + 1;
    for (int i = 0; i < numCars; i++) {
        struct car car = {0, 0, SPEED, 1};
        int row = rand() % ROWS;
        int col = rand() % COLS;
        while (road[row][col]!= 0) {
            row = rand() % ROWS;
            col = rand() % COLS;
        }
        road[row][col] = 1;
        car.row = row;
        car.col = col;
        printf("Car %d starts at (%d, %d)\n", i+1, row, col);
    }
}

// Move the cars
void moveCars() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (road[i][j] == 1) {
                road[i][j] = 0;
                road[(i+1)%ROWS][j] = 1;
                printf("Car %d moves to (%d, %d)\n", road[(i+1)%ROWS][j], i+1, j);
            }
        }
    }
}

// Main function
int main() {
    initCars();
    while (1) {
        system("clear");
        for (int i = 0; i < ROWS; i++) {
            for (int j = 0; j < COLS; j++) {
                if (road[i][j] == 1) {
                    printf("* ");
                } else {
                    printf("- ");
                }
            }
            printf("\n");
        }
        moveCars();
        usleep(500000);
    }
    return 0;
}