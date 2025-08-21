//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100
#define FALSE 0
#define TRUE 1

// Function to initialize board with random values
void initializeBoard(int board[][SIZE]) {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            board[i][j] = rand() % 2;
        }
    }
}

// Function to print the board
void printBoard(int board[][SIZE]) {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            if (board[i][j] == 0) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

// Function to count the number of live neighbors
int countNeighbors(int board[][SIZE], int x, int y) {
    int count = 0;
    int i, j;
    for (i = -1; i <= 1; i++) {
        for (j = -1; j <= 1; j++) {
            if ((i!= 0 || j!= 0) && (x + i >= 0 && x + i < SIZE) && (y + j >= 0 && y + j < SIZE)) {
                if (board[x + i][y + j] == 1) {
                    count++;
                }
            }
        }
    }
    return count;
}

// Function to update board based on current state
void updateBoard(int board[][SIZE]) {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            int neighbors = countNeighbors(board, i, j);
            if (board[i][j] == 1 && (neighbors < 2 || neighbors > 3)) {
                board[i][j] = 0;
            } else if (board[i][j] == 0 && neighbors == 3) {
                board[i][j] = 1;
            }
        }
    }
}

// Function to recursively run the game of life
void gameOfLife(int board[][SIZE], int numGenerations) {
    int i;
    for (i = 0; i < numGenerations; i++) {
        printBoard(board);
        updateBoard(board);
    }
}

int main() {
    srand(time(NULL));
    int board[SIZE][SIZE];
    initializeBoard(board);
    gameOfLife(board, 5);
    return 0;
}