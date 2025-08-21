//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100

// Define the game board as a 2D array
int board[SIZE][SIZE];

// Initialize the game board with random live cells
void initBoard() {
    srand(time(NULL));
    int count = 0;
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = rand() % 2;
            if (board[i][j] == 1) {
                count++;
            }
        }
    }
    printf("Initialized board with %d live cells.\n", count);
}

// Print the current state of the game board
void printBoard() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == 1) {
                printf("*");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

// Count the number of live neighbors for a given cell
int countNeighbors(int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            int nx = (x + i + SIZE) % SIZE;
            int ny = (y + j + SIZE) % SIZE;
            if ((nx >= 0 && nx < SIZE) && (ny >= 0 && ny < SIZE)) {
                count += board[nx][ny];
            }
        }
    }
    return count;
}

// Update the game board based on the rules of the Game of Life
void updateBoard() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            int neighbors = countNeighbors(i, j);
            if (board[i][j] == 1 && (neighbors < 2 || neighbors > 3)) {
                board[i][j] = 0;
            } else if (board[i][j] == 0 && neighbors == 3) {
                board[i][j] = 1;
            }
        }
    }
}

// Main function to run the game loop
int main() {
    initBoard();
    int generation = 0;

    while (1) {
        printBoard();
        updateBoard();
        generation++;

        if (generation == 100) {
            break;
        }
    }

    return 0;
}