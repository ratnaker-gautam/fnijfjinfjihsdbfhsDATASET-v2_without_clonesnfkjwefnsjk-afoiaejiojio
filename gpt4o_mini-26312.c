//GPT-4o-mini DATASET v1.0 Category: Traffic Flow Simulation ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <stdbool.h>
#include <string.h>

#define WIDTH 10
#define HEIGHT 10
#define CAR_COUNT 5
#define EMPTY '.'

typedef struct {
    int x;
    int y;
} Car;

Car cars[CAR_COUNT];

void initializeCars() {
    for (int i = 0; i < CAR_COUNT; i++) {
        cars[i].x = rand() % WIDTH;
        cars[i].y = rand() % HEIGHT;
    }
}

void printGrid(char grid[HEIGHT][WIDTH]) {
    printf("\033[H\033[J"); // Clear screen
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            putchar(grid[y][x]);
        }
        putchar('\n');
    }
}

void updateGrid(char grid[HEIGHT][WIDTH]) {
    memset(grid, EMPTY, sizeof(char) * WIDTH * HEIGHT); // Reset grid
    for (int i = 0; i < CAR_COUNT; i++) {
        grid[cars[i].y][cars[i].x] = 'C'; // Set car position
    }
}

bool moveCar(Car *car) {
    // Move car right for challenge; wrap around if at the edge
    car->x = (car->x + 1) % WIDTH;
    return true;
}

void simulateTraffic(int iterations) {
    char grid[HEIGHT][WIDTH];
    for (int i = 0; i < iterations; i++) {
        for (int j = 0; j < CAR_COUNT; j++) {
            moveCar(&cars[j]); // Move each car
        }
        updateGrid(grid); // Update grid with new positions
        printGrid(grid);  // Print the grid
        usleep(500000);    // Sleep for half a second
    }
}

int main() {
    srand(time(NULL));
    initializeCars();
    int iterations = 20; // Number of simulation steps
    simulateTraffic(iterations);
    return 0;
}