//GPT-4o-mini DATASET v1.0 Category: Traffic Flow Simulation ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define GRID_SIZE 10
#define MAX_CARS 100

typedef struct {
    int x;
    int y;
} Car;

void initialize_grid(char grid[GRID_SIZE][GRID_SIZE]) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j] = '.';
        }
    }
}

void add_cars(Car cars[], int *car_count) {
    for (int i = 0; i < MAX_CARS; i++) {
        if (*car_count < MAX_CARS) {
            cars[*car_count].x = rand() % GRID_SIZE;
            cars[*car_count].y = rand() % GRID_SIZE;
            (*car_count)++;
        }
    }
}

void print_grid(char grid[GRID_SIZE][GRID_SIZE], Car cars[], int car_count) {
    system("clear"); // Clear the console
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j] = '.';
        }
    }
    
    for (int i = 0; i < car_count; i++) {
        if (cars[i].x < GRID_SIZE && cars[i].y < GRID_SIZE) {
            grid[cars[i].x][cars[i].y] = 'C'; // Represent each car as 'C'
        }
    }
    
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            printf("%c ", grid[i][j]);
        }
        printf("\n");
    }
}

void move_cars(Car cars[], int car_count) {
    for (int i = 0; i < car_count; i++) {
        // Simple movement logic: move right, wrap around if at the edge
        cars[i].y = (cars[i].y + 1) % GRID_SIZE;
    }
}

int main() {
    srand(time(NULL)); // Seed random number generator
    char grid[GRID_SIZE][GRID_SIZE];
    Car cars[MAX_CARS];
    int car_count = 0;
    int simulate_time = 100000; // Time delay for simulation in microseconds

    initialize_grid(grid);
    add_cars(cars, &car_count);

    while (1) {
        print_grid(grid, cars, car_count);
        move_cars(cars, car_count);
        usleep(simulate_time);
    }

    return 0;
}