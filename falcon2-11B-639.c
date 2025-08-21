//Falcon2-11B DATASET v1.0 Category: Geometric algorithms ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Define the size of the grid
#define GRID_SIZE 10

// Define the starting and ending points on the grid
#define START_X 0
#define START_Y 0
#define END_X 9
#define END_Y 9

// Define the distance between two points on the grid
#define DISTANCE_X 1
#define DISTANCE_Y 1

// Define a function to get the next point on the grid based on the current point
void getNextPoint(int *x, int *y) {
    // Move up
    if (*x == 0) {
        *x = GRID_SIZE - 1;
        *y = *y - 1;
    }
    // Move down
    else if (*x == GRID_SIZE - 1) {
        *x = 0;
        *y = *y + 1;
    }
    // Move right
    else if (*y == 0) {
        *y = GRID_SIZE - 1;
        *x = *x + 1;
    }
    // Move left
    else if (*y == GRID_SIZE - 1) {
        *y = 0;
        *x = *x - 1;
    }
}

// Define a function to check if the current point is the ending point
bool isEndingPoint(int x, int y) {
    return x == END_X && y == END_Y;
}

// Define a function to check if the current point is within the grid boundaries
bool isWithinGrid(int x, int y) {
    return x >= 0 && x < GRID_SIZE && y >= 0 && y < GRID_SIZE;
}

// Define a function to calculate the distance between two points on the grid
int calculateDistance(int x1, int y1, int x2, int y2) {
    return abs(x1 - x2) + abs(y1 - y2);
}

// Define a function to find the shortest path between two points on the grid
void findShortestPath() {
    int x = START_X;
    int y = START_Y;
    int distance = 0;
    int maxDistance = 0;

    // Keep track of the maximum distance encountered
    while (isWithinGrid(x, y) &&!isEndingPoint(x, y)) {
        distance = calculateDistance(x, y, END_X, END_Y);
        if (distance > maxDistance) {
            maxDistance = distance;
        }
        getNextPoint(&x, &y);
    }

    // Print the shortest path
    printf("Shortest path: (%d, %d)\n", x, y);
    printf("Distance: %d\n", maxDistance);
}

int main() {
    findShortestPath();
    return 0;
}