//GPT-4o-mini DATASET v1.0 Category: Game of Life ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define ROWS 20
#define COLS 20
#define ALIVE 'O'
#define DEAD '.'

// Function prototypes
void initialize(char grid[ROWS][COLS]);
void printGrid(char grid[ROWS][COLS]);
void updateGrid(char grid[ROWS][COLS]);
int getNeighborCount(char grid[ROWS][COLS], int row, int col);
void delay(unsigned int seconds);

int main() {
    char grid[ROWS][COLS];
    
    printf("Welcome to The Funny Game of Life! \n");
    printf("Where cells get to live, die, and pretend they are actors in a sitcom.\n\n");

    initialize(grid);

    // Start the hilarious life of the grid
    while (1) {
        printGrid(grid);
        updateGrid(grid);
        delay(1);  // Wait for a bit to catch our breath between giggles
    }

    return 0;
}

void initialize(char grid[ROWS][COLS]) {
    srand(time(0));  // Seed randomness; because life is random!
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            grid[i][j] = (rand() % 2 == 0) ? ALIVE : DEAD;  // Flip a coin for cell life!
        }
    }
}

void printGrid(char grid[ROWS][COLS]) {
    system("clear");  // Clear the screen for the next episode of cell drama!
    printf("\nHere’s what’s happening in the world today:\n\n");
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            putchar(grid[i][j]);
        }
        putchar('\n');  // A little pause for dramatic effect.
    }
    printf("\n\n");
}

void updateGrid(char grid[ROWS][COLS]) {
    char newGrid[ROWS][COLS];

    // A classic plot twist: cells make new cells or meet their demise.
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            int neighbors = getNeighborCount(grid, i, j);
            if (grid[i][j] == ALIVE) {
                newGrid[i][j] = (neighbors == 2 || neighbors == 3) ? ALIVE : DEAD;  // Alive cells keep their roles correctly!
            } else {
                newGrid[i][j] = (neighbors == 3) ? ALIVE : DEAD;  // Just crashing the party if three neighbors start dancing!
            }
        }
    }

    // Update the grid with the new cast of characters.
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            grid[i][j] = newGrid[i][j];
        }
    }
}

int getNeighborCount(char grid[ROWS][COLS], int row, int col) {
    int count = 0;

    // Check all surrounding cells, just like a nosy neighbor peeking through the curtains!
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0) continue;  // Skip the cell itself; after all it's already in the drama!
            int newRow = row + i, newCol = col + j;

            // Ensure the neighbors don’t go off the grid like a lost traveler!
            if (newRow >= 0 && newRow < ROWS && newCol >= 0 && newCol < COLS) {
                count += (grid[newRow][newCol] == ALIVE) ? 1 : 0;
            }
        }
    }
    return count;
}

void delay(unsigned int seconds) {
    sleep(seconds);  // A pause to bask in the cell’s unpredictable shenanigans!
}