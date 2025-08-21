//Falcon2-11B DATASET v1.0 Category: Game of Life ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the size of the game board
#define BOARD_SIZE 100

// Define the cell state constants
#define ALIVE 1
#define DEAD 0

// Define the cell state array
int cellState[BOARD_SIZE][BOARD_SIZE];

// Function to initialize the cell state array
void initializeCellState() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            cellState[i][j] = DEAD;
        }
    }
}

// Function to display the cell state array
void displayCellState() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%d ", cellState[i][j]);
        }
        printf("\n");
    }
}

// Function to update the cell state array
void updateCellState() {
    // Iterate over each cell in the board
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            // Check the neighboring cells
            int liveNeighbors = 0;
            int x = i - 1;
            int y = j - 1;
            while (x >= 0 && y >= 0) {
                if (cellState[x][y] == ALIVE) {
                    liveNeighbors++;
                }
                x--;
                y--;
            }
            x = i - 1;
            y = j;
            while (x >= 0 && y < BOARD_SIZE) {
                if (cellState[x][y] == ALIVE) {
                    liveNeighbors++;
                }
                x--;
                y++;
            }
            x = i;
            y = j - 1;
            while (x < BOARD_SIZE && y >= 0) {
                if (cellState[x][y] == ALIVE) {
                    liveNeighbors++;
                }
                x++;
                y--;
            }
            x = i;
            y = j;
            while (x < BOARD_SIZE && y < BOARD_SIZE) {
                if (cellState[x][y] == ALIVE) {
                    liveNeighbors++;
                }
                x++;
                y++;
            }
            
            // Update the cell state based on the number of live neighbors
            if (cellState[i][j] == ALIVE && (liveNeighbors < 2 || liveNeighbors > 3)) {
                cellState[i][j] = DEAD;
            } else if (cellState[i][j] == DEAD && liveNeighbors == 3) {
                cellState[i][j] = ALIVE;
            }
        }
    }
}

// Main function
int main() {
    initializeCellState();
    printf("Initial cell state:\n");
    displayCellState();
    updateCellState();
    printf("Updated cell state:\n");
    displayCellState();
    return 0;
}