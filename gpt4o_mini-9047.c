//GPT-4o-mini DATASET v1.0 Category: Traffic Flow Simulation ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10
#define NUM_CARS 10

typedef struct {
    int x, y;
} Car;

void initializeCars(Car cars[], int numCars) {
    for (int i = 0; i < numCars; i++) {
        cars[i].x = rand() % WIDTH;
        cars[i].y = rand() % HEIGHT;
    }
}

void renderGrid(Car cars[], int numCars) {
    char grid[HEIGHT][WIDTH];

    // Initialize grid
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = '.';
        }
    }

    // Place cars on the grid
    for (int i = 0; i < numCars; i++) {
        if (cars[i].x < WIDTH && cars[i].y < HEIGHT) {
            grid[cars[i].y][cars[i].x] = 'C'; // 'C' represents a car
        }
    }

    // Print the grid
    printf("\033[H\033[J"); // Clear the screen
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c ", grid[i][j]);
        }
        printf("\n");
    }
}

void moveCars(Car cars[], int numCars) {
    for (int i = 0; i < numCars; i++) {
        int direction = rand() % 4; // 0: up, 1: down, 2: left, 3: right

        // Move car based on the random direction
        switch (direction) {
            case 0: // Up
                if (cars[i].y > 0) {
                    cars[i].y--;
                }
                break;
            case 1: // Down
                if (cars[i].y < HEIGHT - 1) {
                    cars[i].y++;
                }
                break;
            case 2: // Left
                if (cars[i].x > 0) {
                    cars[i].x--;
                }
                break;
            case 3: // Right
                if (cars[i].x < WIDTH - 1) {
                    cars[i].x++;
                }
                break;
        }
    }
}

int main() {
    srand(time(NULL)); // Seed the random number generator

    Car cars[NUM_CARS];
    
    // Initialize car positions
    initializeCars(cars, NUM_CARS);

    while (1) {
        renderGrid(cars, NUM_CARS);
        moveCars(cars, NUM_CARS);
        usleep(200000); // Sleep for 200 millisecond
    }

    return 0;
}