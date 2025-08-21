//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 50

void init(int board[SIZE][SIZE]) {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            board[i][j] = rand() % 2;
        }
    }
}

void printBoard(int board[SIZE][SIZE]) {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            if (board[i][j] == 1) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void nextGeneration(int board[SIZE][SIZE]) {
    int newBoard[SIZE][SIZE];
    int i, j, k, count;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            count = 0;
            for (k = -1; k <= 1; k++) {
                if ((i + k >= 0) && (i + k < SIZE)) {
                    if (k == 0) {
                        continue;
                    }
                    count += board[(i + k / 2) * 2][j + k];
                }
            }
            if (board[i][j] == 1) {
                newBoard[i][j] = (count < 2) || (count > 3);
            } else {
                newBoard[i][j] = (count == 3);
            }
        }
    }
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            board[i][j] = newBoard[i][j];
        }
    }
}

int main() {
    srand(time(NULL));
    int board[SIZE][SIZE];
    init(board);
    int generation = 0;
    while (1) {
        system("clear");
        printf("Generation %d\n", generation);
        printBoard(board);
        nextGeneration(board);
        generation++;
        usleep(100000);
    }
    return 0;
}