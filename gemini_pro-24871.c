//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

// Define the size of the weather grid
#define GRID_SIZE 100

// Define the different types of weather
enum weather_type {
    CLEAR,
    CLOUDY,
    RAIN,
    SNOW
};

// Define the structure of a weather cell
struct weather_cell {
    enum weather_type type;
    double temperature;
    double humidity;
    double wind_speed;
    double wind_direction;
};

// Create a new weather grid
struct weather_cell grid[GRID_SIZE][GRID_SIZE];

// Initialize the weather grid
void initialize_grid() {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j].type = CLEAR;
            grid[i][j].temperature = 20.0;
            grid[i][j].humidity = 50.0;
            grid[i][j].wind_speed = 0.0;
            grid[i][j].wind_direction = 0.0;
        }
    }
}

// Update the weather grid
void update_grid() {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            // Update the temperature
            grid[i][j].temperature += (rand() % 10) - 5;

            // Update the humidity
            grid[i][j].humidity += (rand() % 10) - 5;

            // Update the wind speed
            grid[i][j].wind_speed += (rand() % 10) - 5;

            // Update the wind direction
            grid[i][j].wind_direction += (rand() % 10) - 5;

            // Check if the weather has changed
            if (grid[i][j].temperature < 0.0) {
                grid[i][j].type = SNOW;
            } else if (grid[i][j].temperature < 10.0) {
                grid[i][j].type = CLOUDY;
            } else if (grid[i][j].temperature < 20.0) {
                grid[i][j].type = RAIN;
            } else {
                grid[i][j].type = CLEAR;
            }
        }
    }
}

// Print the weather grid
void print_grid() {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            switch (grid[i][j].type) {
                case CLEAR:
                    printf(" ");
                    break;
                case CLOUDY:
                    printf(".");
                    break;
                case RAIN:
                    printf(",");
                    break;
                case SNOW:
                    printf("*");
                    break;
            }
        }
        printf("\n");
    }
}

// Main function
int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Initialize the weather grid
    initialize_grid();

    // Update the weather grid
    update_grid();

    // Print the weather grid
    print_grid();

    return 0;
}