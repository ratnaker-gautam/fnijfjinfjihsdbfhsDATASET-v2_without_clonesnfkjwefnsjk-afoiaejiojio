//GPT-4o-mini DATASET v1.0 Category: Pattern printing ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROWS 15
#define MAX_COLS 15

// Function to initialize the grid
void initializeGrid(char grid[MAX_ROWS][MAX_COLS]) {
    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            grid[i][j] = ' ';
        }
    }
}

// Function to print the current state of the grid
void printGrid(char grid[MAX_ROWS][MAX_COLS]) {
    printf("Survivor Camp Coordination (Post-Apocalyptic Style)\n");
    printf("-----------------------------------\n");
    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            printf("| %c ", grid[i][j]);
        }
        printf("|\n");
        printf("-----------------------------------\n");
    }
}

// Function to add a unique pattern in the grid
void drawPattern(char grid[MAX_ROWS][MAX_COLS]) {
    int patternType = rand() % 3; // Randomly choose a pattern

    switch(patternType) {
        case 0:
            // Staggered lines
            for (int i = 0; i < MAX_ROWS; i++) {
                grid[i][i % MAX_COLS] = '#';
            }
            break;
        
        case 1:
            // Diagonal cross
            for (int i = 0; i < MAX_ROWS; i++) {
                grid[i][i] = '*';
                grid[i][MAX_COLS - 1 - i] = '*';
            }
            break;

        case 2:
            // Box border
            for (int i = 0; i < MAX_COLS; i++) {
                grid[0][i] = '=';
                grid[MAX_ROWS - 1][i] = '=';
            }
            for (int i = 0; i < MAX_ROWS; i++) {
                grid[i][0] = '|';
                grid[i][MAX_COLS - 1] = '|';
            }
            break;
    }
}

// Function to simulate environmental conditions
void simulateEnvironment(char grid[MAX_ROWS][MAX_COLS]) {
    // Randomly fill some positions with environmental hazards
    for (int i = 1; i < MAX_ROWS - 1; i++) {
        for (int j = 1; j < MAX_COLS - 1; j++) {
            if (rand() % 5 == 0) {
                grid[i][j] = 'X'; // 'X' for danger
            }
        }
    }
}

// Main program execution
int main() {
    char grid[MAX_ROWS][MAX_COLS];
    srand(time(NULL)); // Seed the random number generator

    // Initialize the grid
    initializeGrid(grid);

    // Draw a unique pattern
    drawPattern(grid);

    // Simulate environmental dangers
    simulateEnvironment(grid);

    // Print the final grid
    printGrid(grid);

    // Survival message
    printf("Survival Assessment: Assess your surroundings carefully.\n");

    return 0;
}