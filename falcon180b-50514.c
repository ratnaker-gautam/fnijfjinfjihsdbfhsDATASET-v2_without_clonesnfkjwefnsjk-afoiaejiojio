//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: genious
#include<stdio.h>
#include<stdlib.h>
#include<time.h>
#define SIZE 30
#define NUM_ROWS SIZE
#define NUM_COLS SIZE


int board[NUM_ROWS][NUM_COLS];

void initBoard() {
    int i, j;
    for (i = 0; i < NUM_ROWS; i++) {
        for (j = 0; j < NUM_COLS; j++) {
            board[i][j] = 0;
        }
    }
}

void printBoard() {
    int i, j;
    for (i = 0; i < NUM_ROWS; i++) {
        for (j = 0; j < NUM_COLS; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

int countNeighbors(int row, int col) {
    int count = 0;
    int i, j;
    for (i = row - 1; i <= row + 1; i++) {
        for (j = col - 1; j <= col + 1; j++) {
            if (i >= 0 && i < NUM_ROWS && j >= 0 && j < NUM_COLS) {
                count += board[i][j];
            }
        }
    }
    return count;
}

void nextGeneration() {
    int i, j;
    for (i = 0; i < NUM_ROWS; i++) {
        for (j = 0; j < NUM_COLS; j++) {
            int neighbors = countNeighbors(i, j);
            if (board[i][j] == 1 && (neighbors < 2 || neighbors > 3)) {
                board[i][j] = 0;
            } else if (board[i][j] == 0 && neighbors == 3) {
                board[i][j] = 1;
            }
        }
    }
}

int main() {
    srand(time(NULL));
    initBoard();
    int x, y;
    printf("Enter the coordinates of the starting cell (row, column): ");
    scanf("%d %d", &x, &y);
    board[x][y] = 1;
    int gen = 0;
    while (1) {
        printBoard();
        nextGeneration();
        gen++;
        if (gen == 50) {
            break;
        }
    }
    return 0;
}