//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 20
#define MAX_RAIN_LEVEL 100
#define MIN_RAIN_LEVEL 0

// Structure to represent a cell
typedef struct {
    int rain_level;
} Cell;

// Function to generate random rain levels
void generate_rain(Cell grid[HEIGHT][WIDTH]) {
    srand(time(NULL));

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j].rain_level = rand() % MAX_RAIN_LEVEL;
        }
    }
}

// Function to print the grid
void print_grid(Cell grid[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%d ", grid[i][j].rain_level);
        }
        printf("\n");
    }
}

// Function to simulate one hour of weather
void simulate_hour(Cell grid[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j].rain_level += rand() % 10 - 5;

            if (grid[i][j].rain_level < MIN_RAIN_LEVEL) {
                grid[i][j].rain_level = MIN_RAIN_LEVEL;
            } else if (grid[i][j].rain_level > MAX_RAIN_LEVEL) {
                grid[i][j].rain_level = MAX_RAIN_LEVEL;
            }
        }
    }
}

// Function to simulate weather for a given number of hours
void simulate_weather(Cell grid[HEIGHT][WIDTH], int hours) {
    for (int i = 0; i < hours; i++) {
        simulate_hour(grid);
    }
}

int main() {
    // Initialize the grid with random rain levels
    Cell grid[HEIGHT][WIDTH];
    generate_rain(grid);

    // Simulate weather for 24 hours
    simulate_weather(grid, 24);

    // Print the final grid
    printf("Weather after 24 hours:\n");
    print_grid(grid);

    return 0;
}