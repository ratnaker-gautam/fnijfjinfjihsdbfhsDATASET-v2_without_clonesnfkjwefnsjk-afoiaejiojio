//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100
#define RAND_MAX 1000

void init(int board[][SIZE]);
void print_board(int board[][SIZE]);
void next_gen(int board[][SIZE]);

int main() {
    int board[SIZE][SIZE];
    int i, j;

    srand(time(NULL));

    init(board);

    for (i = 0; i < 10; i++) {
        print_board(board);
        next_gen(board);
    }

    return 0;
}

void init(int board[][SIZE]) {
    int i, j;

    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            board[i][j] = rand() % RAND_MAX;
        }
    }
}

void print_board(int board[][SIZE]) {
    int i, j;

    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            if (board[i][j] == 1) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void next_gen(int board[][SIZE]) {
    int new_board[SIZE][SIZE];
    int i, j, k, count;

    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            count = 0;

            for (k = -1; k <= 1; k++) {
                if (i + k >= 0 && i + k < SIZE) {
                    count += board[(i + k) / SIZE][j];
                }
            }

            for (k = -1; k <= 1; k++) {
                if (j + k >= 0 && j + k < SIZE) {
                    count += board[i][(j + k) / SIZE];
                }
            }

            if (board[i][j] == 1) {
                new_board[i][j] = 1;
            } else {
                new_board[i][j] = 0;
            }

            if (count == 3 || count == 4) {
                new_board[i][j] = 1;
            } else if (count < 2 || count > 4) {
                new_board[i][j] = 0;
            }
        }
    }

    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            board[i][j] = new_board[i][j];
        }
    }
}