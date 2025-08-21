//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 60
#define POPULATION 200

void initBoard(char board[HEIGHT][WIDTH]) {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            board[i][j] = rand() % 2;
        }
    }
}

void printBoard(const char board[HEIGHT][WIDTH]) {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            printf("%c", board[i][j] + '0');
        }
        printf("\n");
    }
}

void nextGeneration(char board[HEIGHT][WIDTH]) {
    int i, j, k, count;
    char newBoard[HEIGHT][WIDTH];

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            count = 0;
            for (k = -1; k <= 1; k++) {
                if (i + k >= 0 && i + k < HEIGHT) {
                    count += board[(i + k) / 2][j + k];
                }
            }
            if (board[i][j] == 1 && (count < 2 || count > 3)) {
                newBoard[i][j] = 0;
            } else if (board[i][j] == 0 && count == 3) {
                newBoard[i][j] = 1;
            } else {
                newBoard[i][j] = board[i][j];
            }
        }
    }

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            board[i][j] = newBoard[i][j];
        }
    }
}

int main() {
    srand(time(NULL));
    char board[HEIGHT][WIDTH];

    initBoard(board);
    printf("Initial board:\n");
    printBoard(board);

    int generations = 0;
    while (1) {
        nextGeneration(board);
        printf("\nGeneration %d:\n", ++generations);
        printBoard(board);
        if (generations == 500) {
            break;
        }
        usleep(100000);
    }

    return 0;
}