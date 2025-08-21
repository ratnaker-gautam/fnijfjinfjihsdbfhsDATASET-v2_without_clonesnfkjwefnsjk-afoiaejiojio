//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: immersive
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#define SIZE 50

int board[SIZE][SIZE]; // The board where the game is played
int nextBoard[SIZE][SIZE]; // The next generation of cells
int x, y; // The current cell being evaluated
int count = 0; // The number of living cells

void initializeBoard() {
    srand(time(NULL)); // Seed the random number generator with the current time
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = rand() % 2; // Randomly assign a 0 or 1 to each cell
        }
    }
}

void printBoard() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == 1) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void countLivingCells() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == 1) {
                count++;
            }
        }
    }
}

void nextGeneration() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            int livingNeighbors = 0;
            if (i > 0 && board[i-1][j] == 1) {
                livingNeighbors++;
            }
            if (i < SIZE-1 && board[i+1][j] == 1) {
                livingNeighbors++;
            }
            if (j > 0 && board[i][j-1] == 1) {
                livingNeighbors++;
            }
            if (j < SIZE-1 && board[i][j+1] == 1) {
                livingNeighbors++;
            }
            if (livingNeighbors == 3 && board[i][j] == 0) {
                nextBoard[i][j] = 1;
            } else if (livingNeighbors < 2 && board[i][j] == 1) {
                nextBoard[i][j] = 0;
            } else {
                nextBoard[i][j] = board[i][j];
            }
        }
    }
}

void copyBoard(int board[SIZE][SIZE], int nextBoard[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = nextBoard[i][j];
        }
    }
}

int main() {
    int choice;
    do {
        initializeBoard();
        printBoard();
        printf("The current number of living cells is %d\n", count);
        printf("Press 1 to continue or any other key to exit\n");
        scanf("%d", &choice);
        if (choice == 1) {
            nextGeneration();
            copyBoard(board, nextBoard);
        }
    } while (choice == 1);
    return 0;
}