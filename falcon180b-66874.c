//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 50

void init(int board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = rand() % 2;
        }
    }
}

void printBoard(int board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == 1) {
                printf("\033[1;31m");
            } else {
                printf("\033[1;30m");
            }
            printf("%c", '*' + (i * SIZE + j) % 8);
            printf("\033[0m");
        }
        printf("\n");
    }
}

void nextGeneration(int board[SIZE][SIZE]) {
    int newBoard[SIZE][SIZE];

    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            int count = 0;
            if (i > 0 && board[i - 1][j] == 1) {
                count++;
            }
            if (j > 0 && board[i][j - 1] == 1) {
                count++;
            }
            if (i < SIZE - 1 && board[i + 1][j] == 1) {
                count++;
            }
            if (j < SIZE - 1 && board[i][j + 1] == 1) {
                count++;
            }

            if (board[i][j] == 1 && count == 2 || count == 3) {
                newBoard[i][j] = 1;
            } else if (board[i][j] == 1 && count < 2 || count > 3) {
                newBoard[i][j] = 0;
            } else if (board[i][j] == 0 && count == 3) {
                newBoard[i][j] = 1;
            } else {
                newBoard[i][j] = board[i][j];
            }
        }
    }

    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = newBoard[i][j];
        }
    }
}

int main() {
    srand(time(NULL));
    int board[SIZE][SIZE];

    init(board);

    while (1) {
        printBoard(board);
        nextGeneration(board);
        usleep(100000);
    }

    return 0;
}