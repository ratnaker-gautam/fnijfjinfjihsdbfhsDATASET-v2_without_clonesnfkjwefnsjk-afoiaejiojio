//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 50

void init_board(int board[SIZE][SIZE]) {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            board[i][j] = rand() % 2;
        }
    }
}

void print_board(int board[SIZE][SIZE]) {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

void next_generation(int board[SIZE][SIZE]) {
    int new_board[SIZE][SIZE];
    int i, j, k, count;

    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            count = 0;

            for (k = -1; k <= 1; k++) {
                if (i + k >= 0 && i + k < SIZE) {
                    count += board[(i + k) / 2][(j + k) / 2];
                }
            }

            new_board[i][j] = (count == 3) || (count == 2 && board[i][j] == 1);
        }
    }

    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            board[i][j] = new_board[i][j];
        }
    }
}

int main() {
    int board[SIZE][SIZE];
    int i, j, k;
    srand(time(NULL));

    init_board(board);

    while (1) {
        system("clear");
        print_board(board);

        for (i = 0; i < SIZE; i++) {
            for (j = 0; j < SIZE; j++) {
                if (board[i][j] == 0 && rand() % 2 == 0) {
                    board[i][j] = 1;
                }
            }
        }

        next_generation(board);

        usleep(100000);
    }

    return 0;
}