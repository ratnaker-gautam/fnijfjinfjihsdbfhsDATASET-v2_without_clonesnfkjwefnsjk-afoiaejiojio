//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 50
#define HEIGHT 30
#define BORN 3
#define SURVIVE 2
#define DEATH 3

// Function to initialize the game board
void initBoard(int board[HEIGHT][WIDTH]) {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            board[i][j] = rand() % 2;
        }
    }
}

// Function to print the game board
void printBoard(int board[HEIGHT][WIDTH]) {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            if (board[i][j] == 1) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

// Function to count the number of live neighbors around a cell
int countNeighbors(int board[HEIGHT][WIDTH], int x, int y) {
    int count = 0;
    int i, j;
    for (i = -1; i <= 1; i++) {
        for (j = -1; j <= 1; j++) {
            if (i == 0 && j == 0) {
                continue;
            }
            int nx = x + i;
            int ny = y + j;
            if (nx >= 0 && nx < WIDTH && ny >= 0 && ny < HEIGHT) {
                count += board[ny][nx];
            }
        }
    }
    return count;
}

// Function to update the game board
void updateBoard(int board[HEIGHT][WIDTH]) {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            int neighbors = countNeighbors(board, i, j);
            if (board[i][j] == 1 && (neighbors < BORN || neighbors > SURVIVE)) {
                board[i][j] = 0;
            } else if (board[i][j] == 0 && neighbors == SURVIVE) {
                board[i][j] = 1;
            }
        }
    }
}

// Function to run the game for a specified number of generations
void runGame(int board[HEIGHT][WIDTH], int generations) {
    int i;
    initBoard(board);
    for (i = 0; i < generations; i++) {
        printBoard(board);
        updateBoard(board);
    }
}

int main() {
    srand(time(NULL));
    int board[HEIGHT][WIDTH];
    int generations = 10;
    runGame(board, generations);
    return 0;
}