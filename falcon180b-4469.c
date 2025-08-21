//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 50
#define COLS 50

void initBoard(int board[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            board[i][j] = rand() % 2;
        }
    }
}

void printBoard(int board[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (board[i][j] == 1) {
                printf("* ");
            } else {
                printf("- ");
            }
        }
        printf("\n");
    }
}

void nextGeneration(int board[ROWS][COLS]) {
    int newBoard[ROWS][COLS];

    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            int liveNeighbors = 0;

            if (i > 0 && board[i - 1][j] == 1) {
                liveNeighbors++;
            }
            if (i < ROWS - 1 && board[i + 1][j] == 1) {
                liveNeighbors++;
            }
            if (j > 0 && board[i][j - 1] == 1) {
                liveNeighbors++;
            }
            if (j < COLS - 1 && board[i][j + 1] == 1) {
                liveNeighbors++;
            }

            if (liveNeighbors == 3 || liveNeighbors == 2 && board[i][j] == 1) {
                newBoard[i][j] = 1;
            } else {
                newBoard[i][j] = 0;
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
    srand(time(NULL));
    int board[ROWS][COLS];
    initBoard(board);

    int running = 1;

    while (running) {
        printBoard(board);
        printf("Press any key to continue or 'q' to quit.\n");

        char c = getchar();
        if (c == 'q') {
            running = 0;
        }

        nextGeneration(board);
    }

    return 0;
}