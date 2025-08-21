//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30

void init(char board[ROWS][COLS]);
void printBoard(char board[ROWS][COLS]);
void percolate(char board[ROWS][COLS]);
int countAdjacent(char board[ROWS][COLS], int x, int y);

int main() {
    srand(time(NULL));
    char board[ROWS][COLS];
    init(board);
    printBoard(board);
    percolate(board);
    return 0;
}

void init(char board[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            board[i][j] = rand() % 2; // Randomly assign 0 or 1 to each cell
        }
    }
}

void printBoard(char board[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

void percolate(char board[ROWS][COLS]) {
    int x, y;
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (board[i][j] == 1 && countAdjacent(board, i, j) == 0) {
                board[i][j] = 0;
            }
        }
    }
}

int countAdjacent(char board[ROWS][COLS], int x, int y) {
    int count = 0;
    if (x > 0 && board[x - 1][y] == 1) count++;
    if (x < COLS - 1 && board[x + 1][y] == 1) count++;
    if (y > 0 && board[x][y - 1] == 1) count++;
    if (y < ROWS - 1 && board[x][y + 1] == 1) count++;
    return count;
}