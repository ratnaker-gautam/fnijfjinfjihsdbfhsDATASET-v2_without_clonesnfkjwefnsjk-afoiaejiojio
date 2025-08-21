//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 20
#define NUM_ITERATIONS 5

void initialize(int board[SIZE][SIZE]) {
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
                    count += board[(i + k) / 2][j];
                }
            }
            for (k = -1; k <= 1; k++) {
                if (j + k >= 0 && j + k < SIZE) {
                    count += board[i][(j + k) / 2];
                }
            }
            new_board[i][j] = (count == 3) || (count == 4);
        }
    }

    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            board[i][j] = new_board[i][j];
        }
    }
}

int main() {
    srand(time(NULL));
    int board[SIZE][SIZE];

    initialize(board);
    printf("Initial board:\n");
    print_board(board);

    for (int i = 0; i < NUM_ITERATIONS; i++) {
        next_generation(board);
        printf("Board after iteration %d:\n", i + 1);
        print_board(board);
        printf("\n");
    }

    return 0;
}