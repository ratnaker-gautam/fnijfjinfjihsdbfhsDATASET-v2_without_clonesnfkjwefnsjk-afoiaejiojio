//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <stdbool.h>

#define SIZE 50

void init(int board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = rand() % 2;
        }
    }
}

void print_board(int board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

void next_generation(int board[SIZE][SIZE]) {
    int new_board[SIZE][SIZE];
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            int count = 0;
            for (int k = -1; k <= 1; k++) {
                for (int l = -1; l <= 1; l++) {
                    if ((k!= 0 || l!= 0) && (i + k >= 0 && i + k < SIZE) && (j + l >= 0 && j + l < SIZE)) {
                        if (board[(i + k) / 2][(j + l) / 2]) {
                            count++;
                        }
                    }
                }
            }
            if (board[i][j] == 1 && (count < 2 || count > 3)) {
                new_board[i][j] = 0;
            } else if (board[i][j] == 0 && count == 3) {
                new_board[i][j] = 1;
            } else {
                new_board[i][j] = board[i][j];
            }
        }
    }
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = new_board[i][j];
        }
    }
}

int main() {
    srand(time(NULL));
    int board[SIZE][SIZE];
    init(board);
    print_board(board);

    while (true) {
        next_generation(board);
        print_board(board);
        usleep(100000);
    }

    return 0;
}