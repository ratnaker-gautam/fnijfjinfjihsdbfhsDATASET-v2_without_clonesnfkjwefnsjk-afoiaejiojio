//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 40

// Define the board
char board[ROWS][COLS];

// Function to initialize the board with random values
void initBoard() {
    srand(time(NULL));
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            board[i][j] = rand() % 2;
        }
    }
}

// Function to print the board
void printBoard() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (board[i][j] == 1) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

// Function to count the number of live neighbors
int countLiveNeighbors(int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if ((i!= 0 || j!= 0) && board[(x + i + ROWS) % ROWS][(y + j + COLS) % COLS] == 1) {
                count++;
            }
        }
    }
    return count;
}

// Function to update the board
void updateBoard() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            int liveNeighbors = countLiveNeighbors(i, j);
            if (board[i][j] == 1) {
                if (liveNeighbors < 2 || liveNeighbors > 3) {
                    board[i][j] = 0;
                }
            } else {
                if (liveNeighbors == 3) {
                    board[i][j] = 1;
                }
            }
        }
    }
}

// Function to simulate one generation
void simulateGeneration() {
    printBoard();
    updateBoard();
}

int main() {
    initBoard();
    int generations = 0;
    while (1) {
        simulateGeneration();
        generations++;
        if (generations == 100) {
            break;
        }
    }
    return 0;
}