//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the size of the weather grid
#define GRID_SIZE 100

// Define the different weather types
typedef enum {
    SUNNY,
    CLOUDY,
    RAINY,
    STORMY
} weather_type;

// Define the weather grid
weather_type weather_grid[GRID_SIZE][GRID_SIZE];

// Initialize the weather grid
void init_weather_grid() {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            weather_grid[i][j] = SUNNY;
        }
    }
}

// Update the weather grid
void update_weather_grid() {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            // Get the current weather type
            weather_type current_weather = weather_grid[i][j];

            // Get the random weather type
            weather_type random_weather = rand() % 4;

            // Update the weather type
            if (random_weather != current_weather) {
                weather_grid[i][j] = random_weather;
            }
        }
    }
}

// Print the weather grid
void print_weather_grid() {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            // Get the current weather type
            weather_type current_weather = weather_grid[i][j];

            // Print the weather type
            switch (current_weather) {
                case SUNNY:
                    printf("S ");
                    break;
                case CLOUDY:
                    printf("C ");
                    break;
                case RAINY:
                    printf("R ");
                    break;
                case STORMY:
                    printf("T ");
                    break;
            }
        }
        printf("\n");
    }
}

int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Initialize the weather grid
    init_weather_grid();

    // Update the weather grid
    update_weather_grid();

    // Print the weather grid
    print_weather_grid();

    return 0;
}