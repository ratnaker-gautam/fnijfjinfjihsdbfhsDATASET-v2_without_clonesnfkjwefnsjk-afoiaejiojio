//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 100 // Number of grid cells

// Weather data structure
typedef struct {
    int temperature; // in Celsius
    int humidity;    // in %
    int windSpeed;   // in km/h
    int precipitation; // in mm
} Weather;

// Grid of weather data
Weather grid[N][N];

// Print the weather grid
void printGrid() {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf("%d %d %d %d  ", grid[i][j].temperature, grid[i][j].humidity, grid[i][j].windSpeed, grid[i][j].precipitation);
        }
        printf("\n");
    }
}

// Update the weather grid
void updateGrid() {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            // Update temperature
            grid[i][j].temperature += (rand() % 3) - 1;
            
            // Update humidity
            grid[i][j].humidity += (rand() % 3) - 1;
            
            // Update wind speed
            grid[i][j].windSpeed += (rand() % 3) - 1;
            
            // Update precipitation
            if (rand() % 100 < 1) {
                grid[i][j].precipitation += (rand() % 10);
            }
        }
    }
}

// Main function
int main() {
    // Initialize the random number generator
    srand(time(NULL));
    
    // Initialize the weather grid
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            grid[i][j].temperature = 20;
            grid[i][j].humidity = 50;
            grid[i][j].windSpeed = 10;
            grid[i][j].precipitation = 0;
        }
    }
    
    // Print the initial weather grid
    printGrid();
    
    // Update the weather grid 10 times
    for (int i = 0; i < 10; i++) {
        updateGrid();
        printGrid();
    }
    
    return 0;
}