//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ROWS 10
#define NUM_COLS 20
#define NUM_CARS 50
#define NUM_INTERSECTIONS 10

typedef struct {
    int id;
    int row;
    int col;
    int speed;
    int direction;
} Car;

typedef struct {
    int numCars;
    int numIntersections;
    int grid[NUM_ROWS][NUM_COLS];
    Car cars[NUM_CARS];
} TrafficSimulation;

void initSimulation(TrafficSimulation* sim) {
    srand(time(NULL));
    for (int i = 0; i < NUM_ROWS; i++) {
        for (int j = 0; j < NUM_COLS; j++) {
            sim->grid[i][j] = 0;
        }
    }
    for (int i = 0; i < NUM_CARS; i++) {
        sim->cars[i].id = i;
        sim->cars[i].row = rand() % NUM_ROWS;
        sim->cars[i].col = rand() % NUM_COLS;
        sim->cars[i].speed = rand() % 10 + 1;
        sim->cars[i].direction = rand() % 4;
    }
    sim->numCars = NUM_CARS;
    sim->numIntersections = NUM_INTERSECTIONS;
}

void printSimulation(TrafficSimulation* sim) {
    for (int i = 0; i < NUM_ROWS; i++) {
        for (int j = 0; j < NUM_COLS; j++) {
            if (sim->grid[i][j] == 1) {
                printf("X");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

void moveCars(TrafficSimulation* sim) {
    for (int i = 0; i < sim->numCars; i++) {
        int row = sim->cars[i].row;
        int col = sim->cars[i].col;
        int speed = sim->cars[i].speed;
        int direction = sim->cars[i].direction;

        if (direction == 0) {
            row--;
        } else if (direction == 1) {
            row++;
        } else if (direction == 2) {
            col--;
        } else {
            col++;
        }

        if (row < 0 || row >= NUM_ROWS || col < 0 || col >= NUM_COLS) {
            continue;
        }

        if (sim->grid[row][col] == 1) {
            sim->cars[i].direction = (direction + 2) % 4;
        }

        sim->cars[i].row = row;
        sim->cars[i].col = col;
    }
}

void checkIntersections(TrafficSimulation* sim) {
    for (int i = 0; i < sim->numIntersections; i++) {
        int row = rand() % NUM_ROWS;
        int col = rand() % NUM_COLS;

        if (sim->grid[row][col] == 0) {
            sim->grid[row][col] = 1;
        }
    }
}

int main() {
    TrafficSimulation sim;
    initSimulation(&sim);

    while (1) {
        moveCars(&sim);
        checkIntersections(&sim);

        printf("Press ENTER to continue...\n");
        getchar();

        printSimulation(&sim);
    }

    return 0;
}