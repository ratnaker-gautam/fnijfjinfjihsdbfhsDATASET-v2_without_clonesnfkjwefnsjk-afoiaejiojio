//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROW 50
#define COL 50

int board[ROW][COL];

void initBoard() {
    srand(time(NULL));
    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COL; j++) {
            board[i][j] = rand() % 2;
        }
    }
}

void printBoard() {
    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COL; j++) {
            if (board[i][j] == 1) {
                printf("* ");
            } else {
                printf("  ");
            }
        }
        printf("\n");
    }
}

void nextGeneration() {
    int count = 0;
    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COL; j++) {
            int neighbors = 0;
            if (i > 0 && board[i - 1][j] == 1) {
                neighbors++;
            }
            if (i < ROW - 1 && board[i + 1][j] == 1) {
                neighbors++;
            }
            if (j > 0 && board[i][j - 1] == 1) {
                neighbors++;
            }
            if (j < COL - 1 && board[i][j + 1] == 1) {
                neighbors++;
            }
            if (neighbors == 3 || neighbors == 2 && board[i][j] == 1) {
                board[i][j] = 1;
                count++;
            } else if (neighbors == 1 && board[i][j] == 1) {
                board[i][j] = 0;
            } else if (neighbors == 3 && board[i][j] == 0) {
                board[i][j] = 1;
                count++;
            }
        }
    }
}

int main() {
    initBoard();
    int generation = 0;
    while (1) {
        printBoard();
        printf("Generation %d\n", generation++);
        nextGeneration();
        usleep(100000);
        system("clear");
    }
    return 0;
}