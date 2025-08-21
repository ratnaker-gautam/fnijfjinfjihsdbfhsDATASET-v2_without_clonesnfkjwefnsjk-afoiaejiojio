//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 50
#define HEIGHT 25
#define NEIGHBORS 8

// Function to initialize the game board
void initBoard(char board[HEIGHT][WIDTH]) {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            board[i][j] = rand() % 2; // Randomly set each cell to alive or dead
        }
    }
}

// Function to print the game board
void printBoard(char board[HEIGHT][WIDTH]) {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            if (board[i][j] == 1) {
                printf("x");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

// Function to count the number of alive neighbors of a cell
int countNeighbors(char board[HEIGHT][WIDTH], int x, int y) {
    int count = 0;
    int i, j;
    for (i = -1; i <= 1; i++) {
        for (j = -1; j <= 1; j++) {
            if ((i!= 0 || j!= 0) && (x + i >= 0 && x + i < WIDTH) && (y + j >= 0 && y + j < HEIGHT)) {
                count += board[y + i][x + j];
            }
        }
    }
    return count;
}

// Function to update the game board
void updateBoard(char board[HEIGHT][WIDTH]) {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            int neighbors = countNeighbors(board, i, j);
            if (board[i][j] == 1 && (neighbors < 2 || neighbors > 3)) {
                board[i][j] = 0; // Cell dies due to underpopulation or overpopulation
            } else if (board[i][j] == 0 && neighbors == 3) {
                board[i][j] = 1; // Cell comes to life due to reproduction
            }
        }
    }
}

// Function to simulate one generation of the game
void simulateGeneration(char board[HEIGHT][WIDTH]) {
    printBoard(board);
    updateBoard(board);
}

// Main function
int main() {
    srand(time(NULL));
    char board[HEIGHT][WIDTH];
    initBoard(board);
    int generation = 0;

    while (1) {
        simulateGeneration(board);
        generation++;
        printf("Generation %d:\n", generation);
        if (generation == 100) {
            break;
        }
    }

    return 0;
}