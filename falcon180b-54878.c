//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 50
#define TRUE 1
#define FALSE 0

int board[SIZE][SIZE];

// Function to create initial board
void createBoard() {
    int i, j;
    srand(time(NULL));
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            board[i][j] = rand() % 2;
        }
    }
}

// Function to print board
void printBoard() {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            if (board[i][j] == TRUE) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

// Function to count neighbors
int countNeighbors(int x, int y) {
    int count = 0;
    int i, j;
    for (i = -1; i <= 1; i++) {
        for (j = -1; j <= 1; j++) {
            if (i == 0 && j == 0) {
                continue;
            }
            if ((x + i >= 0 && x + i < SIZE) && (y + j >= 0 && y + j < SIZE)) {
                count += board[x + i][y + j];
            }
        }
    }
    return count;
}

// Function to update board
void updateBoard() {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            int neighbors = countNeighbors(i, j);
            if (board[i][j] == TRUE) {
                if (neighbors < 2) {
                    board[i][j] = FALSE;
                }
            } else {
                if (neighbors == 3) {
                    board[i][j] = TRUE;
                }
            }
        }
    }
}

// Function to run game
void game() {
    int i, j;
    createBoard();
    while (1) {
        printBoard();
        updateBoard();
        system("clear");
    }
}

int main() {
    game();
    return 0;
}