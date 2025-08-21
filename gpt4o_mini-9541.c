//GPT-4o-mini DATASET v1.0 Category: Traffic Flow Simulation ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define GRID_SIZE 10
#define NUM_CARS 5
#define MAX_STEPS 20

typedef struct {
    int x;
    int y;
} Car;

void initializeCars(Car cars[]);
void printGrid(Car cars[]);
void moveCar(Car *car);
int isCarAtPosition(Car cars[], int count, int x, int y);

int main() {
    Car cars[NUM_CARS];
    srand(time(NULL));
    
    initializeCars(cars);
    
    for (int step = 0; step < MAX_STEPS; step++) {
        system("clear"); // Clear the console for better visualization (Linux)
        printGrid(cars);
        for (int i = 0; i < NUM_CARS; i++) {
            moveCar(&cars[i]);
        }
        usleep(500000); // Sleep for half a second between steps
    }
    
    return 0;
}

void initializeCars(Car cars[]) {
    for (int i = 0; i < NUM_CARS; i++) {
        cars[i].x = rand() % GRID_SIZE;
        cars[i].y = rand() % GRID_SIZE;
    }
}

void printGrid(Car cars[]) {
    char grid[GRID_SIZE][GRID_SIZE];
    
    // Initialize grid with empty spaces
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j] = '.';
        }
    }

    // Place cars on the grid
    for (int i = 0; i < NUM_CARS; i++) {
        if (cars[i].x >= 0 && cars[i].x < GRID_SIZE &&
            cars[i].y >= 0 && cars[i].y < GRID_SIZE) {
            grid[cars[i].y][cars[i].x] = 'C';
        }
    }

    // Print the grid
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            printf("%c ", grid[i][j]);
        }
        printf("\n");
    }
}

void moveCar(Car *car) {
    // Random directions for x and y: -1 (left/up), 0 (stay), +1 (right/down)
    int directionX = (rand() % 3) - 1;
    int directionY = (rand() % 3) - 1;

    int newX = car->x + directionX;
    int newY = car->y + directionY;

    // Check for boundaries
    if (newX >= 0 && newX < GRID_SIZE && newY >= 0 && newY < GRID_SIZE) {
        // Check if another car is at the new position
        if (!isCarAtPosition(car, NUM_CARS, newX, newY)) {
            car->x = newX;
            car->y = newY;
        }
    }
}

int isCarAtPosition(Car cars[], int count, int x, int y) {
    for (int i = 0; i < count; i++) {
        if (cars[i].x == x && cars[i].y == y) {
            return 1; // Found car at position
        }
    }
    return 0; // No car at position
}