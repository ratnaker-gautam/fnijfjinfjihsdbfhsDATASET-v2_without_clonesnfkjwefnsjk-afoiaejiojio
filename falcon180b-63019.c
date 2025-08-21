//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 10
#define COLS 10
#define ALIVE 1
#define DEAD 0

// Function to randomly initialize the board
void initBoard(int board[ROWS][COLS]) {
    srand(time(NULL));
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            board[i][j] = rand() % 2;
        }
    }
}

// Function to print the current state of the board
void printBoard(int board[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (board[i][j] == ALIVE) {
                printf("* ");
            } else {
                printf("- ");
            }
        }
        printf("\n");
    }
}

// Function to calculate the next state of the board
void nextState(int board[ROWS][COLS]) {
    int newBoard[ROWS][COLS];

    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            int aliveNeighbors = 0;

            if (i > 0 && board[i - 1][j] == ALIVE) {
                aliveNeighbors++;
            }

            if (i < ROWS - 1 && board[i + 1][j] == ALIVE) {
                aliveNeighbors++;
            }

            if (j > 0 && board[i][j - 1] == ALIVE) {
                aliveNeighbors++;
            }

            if (j < COLS - 1 && board[i][j + 1] == ALIVE) {
                aliveNeighbors++;
            }

            if (aliveNeighbors == 3 || aliveNeighbors == 2 && board[i][j] == ALIVE) {
                newBoard[i][j] = ALIVE;
            } else {
                newBoard[i][j] = DEAD;
            }
        }
    }

    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            board[i][j] = newBoard[i][j];
        }
    }
}

int main() {
    int board[ROWS][COLS];

    initBoard(board);

    while (1) {
        printBoard(board);
        nextState(board);
        printf("\nPress enter to continue...\n");
        getchar();
    }

    return 0;
}