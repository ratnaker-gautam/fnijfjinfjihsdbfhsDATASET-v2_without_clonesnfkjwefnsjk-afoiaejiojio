//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 100
#define COLS 100
#define NEIGHS 8

// Define the game board as a 2D array
int board[ROWS][COLS];

// Initialize the game board with random values
void initBoard() {
    srand(time(NULL));
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            board[i][j] = rand() % 2;
        }
    }
}

// Print the game board in ASCII format
void printBoard() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%c", board[i][j]? '*' : '.');
        }
        printf("\n");
    }
}

// Count the number of live neighbors around a cell
int countNeighbors(int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0)
                continue;
            int nx = x + i;
            int ny = y + j;
            if (nx >= 0 && nx < ROWS && ny >= 0 && ny < COLS && board[nx][ny]) {
                count++;
            }
        }
    }
    return count;
}

// Update the game board based on the rules of the Game of Life
void updateBoard() {
    int newBoard[ROWS][COLS];
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            int count = countNeighbors(i, j);
            if (board[i][j]) {
                if (count < 2 || count > 3) {
                    newBoard[i][j] = 0;
                } else {
                    newBoard[i][j] = 1;
                }
            } else {
                if (count == 3) {
                    newBoard[i][j] = 1;
                } else {
                    newBoard[i][j] = 0;
                }
            }
        }
    }
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            board[i][j] = newBoard[i][j];
        }
    }
}

// Main function to run the game loop
int main() {
    initBoard();
    while (1) {
        printBoard();
        updateBoard();
        usleep(100000);
    }
    return 0;
}