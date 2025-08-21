//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define ROWS 20
#define COLS 30

// Define the game board
int gameBoard[ROWS][COLS];

// Initialize the game board
void initializeBoard() {
    int i, j;
    for(i = 0; i < ROWS; i++) {
        for(j = 0; j < COLS; j++) {
            gameBoard[i][j] = rand() % 2;
        }
    }
}

// Print the game board
void printBoard() {
    int i, j;
    for(i = 0; i < ROWS; i++) {
        for(j = 0; j < COLS; j++) {
            if(gameBoard[i][j] == 0) {
                printf("  ");
            } else {
                printf("* ");
            }
        }
        printf("\n");
    }
}

// Count the number of live neighbors
int countLiveNeighbors(int x, int y) {
    int count = 0;
    int i, j;
    for(i = -1; i <= 1; i++) {
        for(j = -1; j <= 1; j++) {
            if((i!= 0 || j!= 0) && gameBoard[(x + i + ROWS) % ROWS][(y + j + COLS) % COLS] == 1) {
                count++;
            }
        }
    }
    return count;
}

// Update the game board
void updateBoard() {
    int i, j;
    for(i = 0; i < ROWS; i++) {
        for(j = 0; j < COLS; j++) {
            int liveNeighbors = countLiveNeighbors(i, j);
            if(gameBoard[i][j] == 1) {
                if(liveNeighbors < 2) {
                    gameBoard[i][j] = 0;
                }
            } else {
                if(liveNeighbors == 3) {
                    gameBoard[i][j] = 1;
                }
            }
        }
    }
}

// Main function
int main() {
    srand(time(NULL));
    initializeBoard();
    int currentGeneration = 0;
    while(true) {
        printBoard();
        printf("\n");
        currentGeneration++;
        updateBoard();
        if(currentGeneration % 100 == 0) {
            printf("Generation: %d\n", currentGeneration);
        }
    }
    return 0;
}