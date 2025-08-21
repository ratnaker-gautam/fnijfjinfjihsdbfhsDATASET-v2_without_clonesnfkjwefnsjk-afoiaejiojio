//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 50
#define BORN 3
#define SURVIVE 2
#define DIE 1
#define EMPTY 0

void initBoard(int board[SIZE][SIZE]);
void printBoard(int board[SIZE][SIZE]);
void countNeighbors(int board[SIZE][SIZE], int x, int y, int count[4]);
void nextGeneration(int board[SIZE][SIZE]);

int main() {
    int board[SIZE][SIZE];
    int x, y;
    int count[4] = {0};

    initBoard(board);

    while(1) {
        system("clear");
        printBoard(board);
        printf("\nPress any key to continue...\n");
        getchar();
        nextGeneration(board);
    }

    return 0;
}

void initBoard(int board[SIZE][SIZE]) {
    int x, y;

    srand(time(NULL));

    for (x = 0; x < SIZE; x++) {
        for (y = 0; y < SIZE; y++) {
            board[x][y] = rand() % 2;
        }
    }
}

void printBoard(int board[SIZE][SIZE]) {
    int x, y;

    for (x = 0; x < SIZE; x++) {
        for (y = 0; y < SIZE; y++) {
            if (board[x][y] == EMPTY) {
                printf("  ");
            } else {
                printf("* ");
            }
        }
        printf("\n");
    }
}

void countNeighbors(int board[SIZE][SIZE], int x, int y, int count[4]) {
    int i, j;

    for (i = -1; i <= 1; i++) {
        for (j = -1; j <= 1; j++) {
            if ((x + i >= 0 && x + i < SIZE) && (y + j >= 0 && y + j < SIZE)) {
                count[0] += board[x + i][y + j];
                count[1] += board[x + i][y];
                count[2] += board[x][y + j];
                count[3] += board[x][y];
            }
        }
    }
}

void nextGeneration(int board[SIZE][SIZE]) {
    int x, y;
    int count[4];

    for (x = 0; x < SIZE; x++) {
        for (y = 0; y < SIZE; y++) {
            countNeighbors(board, x, y, count);

            if (board[x][y] == EMPTY) {
                if (count[0] == BORN || count[0] == BORN + 1) {
                    board[x][y] = 1;
                }
            } else {
                if (count[0] == SURVIVE || count[0] == SURVIVE + 1) {
                    board[x][y] = 1;
                } else {
                    board[x][y] = 0;
                }
            }
        }
    }
}