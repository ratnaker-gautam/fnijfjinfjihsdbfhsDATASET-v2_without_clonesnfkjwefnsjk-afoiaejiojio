//GPT-4o-mini DATASET v1.0 Category: Pixel Art Generator ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 40
#define HEIGHT 20

// Define pixel characters
const char* EMPTY = "  ";
const char* STAR = "🌟";
const char* PLANET = "🌍";
const char* SHIP = "🚀";

// Function to initialize the pixel art grid
void initializeGrid(char grid[HEIGHT][WIDTH][3]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            snprintf(grid[i][j], 3, "%s", EMPTY);
        }
    }
}

// Function to add stars randomly
void addStars(char grid[HEIGHT][WIDTH][3], int numberOfStars) {
    for (int i = 0; i < numberOfStars; i++) {
        int x = rand() % WIDTH;
        int y = rand() % HEIGHT;
        snprintf(grid[y][x], 3, "%s", STAR);
    }
}

// Function to add planets randomly
void addPlanets(char grid[HEIGHT][WIDTH][3], int numberOfPlanets) {
    for (int i = 0; i < numberOfPlanets; i++) {
        int x = rand() % WIDTH;
        int y = rand() % HEIGHT;
        snprintf(grid[y][x], 3, "%s", PLANET);
    }
}

// Function to add a spaceship at a specified location
void addSpaceship(char grid[HEIGHT][WIDTH][3], int x, int y) {
    if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
        snprintf(grid[y][x], 3, "%s", SHIP);
    }
}

// Function to print the grid
void printGrid(char grid[HEIGHT][WIDTH][3]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%s", grid[i][j]);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL)); // Seed for random generation
    char grid[HEIGHT][WIDTH][3];

    initializeGrid(grid);

    // Add random stars and planets
    addStars(grid, 50);       // Add 50 stars
    addPlanets(grid, 5);      // Add 5 planets
    addSpaceship(grid, 20, 10); // Add a spaceship

    // Print the generated pixel art
    printGrid(grid);

    return 0;
}