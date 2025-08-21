//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_X 100
#define MAX_Y 50

// Structure to represent a cell in the grid
typedef struct {
    int temp;
    int humidity;
} Cell;

// Function to initialize the grid with random weather conditions
void init_grid(Cell grid[MAX_X][MAX_Y]) {
    srand(time(NULL));

    for (int x = 0; x < MAX_X; x++) {
        for (int y = 0; y < MAX_Y; y++) {
            grid[x][y].temp = rand() % 101;
            grid[x][y].humidity = rand() % 101;
        }
    }
}

// Function to print the current weather conditions in the grid
void print_grid(Cell grid[MAX_X][MAX_Y]) {
    for (int x = 0; x < MAX_X; x++) {
        for (int y = 0; y < MAX_Y; y++) {
            printf("%.2d ", grid[x][y].temp);
        }
        printf("\n");
    }
}

// Function to update the weather conditions in the grid based on the current conditions and a weather forecast
void update_grid(Cell grid[MAX_X][MAX_Y], Cell forecast[MAX_X][MAX_Y]) {
    for (int x = 0; x < MAX_X; x++) {
        for (int y = 0; y < MAX_Y; y++) {
            // Apply the weather forecast to the current conditions
            grid[x][y].temp += forecast[x][y].temp;
            grid[x][y].humidity += forecast[x][y].humidity;

            // Clamp the updated conditions to valid ranges
            grid[x][y].temp = (grid[x][y].temp < 0)? 0 : (grid[x][y].temp > 100)? 100 : grid[x][y].temp;
            grid[x][y].humidity = (grid[x][y].humidity < 0)? 0 : (grid[x][y].humidity > 100)? 100 : grid[x][y].humidity;
        }
    }
}

// Function to generate a random weather forecast for the next day
void generate_forecast(Cell forecast[MAX_X][MAX_Y]) {
    srand(time(NULL));

    for (int x = 0; x < MAX_X; x++) {
        for (int y = 0; y < MAX_Y; y++) {
            forecast[x][y].temp = rand() % 101 - 50;
            forecast[x][y].humidity = rand() % 101 - 50;
        }
    }
}

int main() {
    Cell grid[MAX_X][MAX_Y];
    Cell forecast[MAX_X][MAX_Y];

    init_grid(grid);
    generate_forecast(forecast);

    int days = 0;

    while (days < 365) {
        print_grid(grid);
        printf("\nForecast for tomorrow:\n");
        print_grid(forecast);

        update_grid(grid, forecast);

        days++;

        if (days % 7 == 0) {
            generate_forecast(forecast);
        }
    }

    return 0;
}