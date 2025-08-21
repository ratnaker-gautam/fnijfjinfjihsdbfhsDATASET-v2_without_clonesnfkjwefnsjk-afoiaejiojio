//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define HEIGHT 20
#define WIDTH 40
#define PIPES 200
#define RANDOM_SEED 123456789
#define DROP_PROBABILITY 0.5
#define DROP_SIZE 0.1

int main() {
    srand(RANDOM_SEED);
    int i, j, k;
    double prob;
    char board[HEIGHT][WIDTH];

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            board[i][j] = '.';
        }
    }

    for (k = 0; k < PIPES; k++) {
        i = rand() % HEIGHT;
        j = rand() % WIDTH;
        board[i][j] = '|';
    }

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            if (board[i][j] == '.') {
                prob = rand() / (double) RAND_MAX;
                if (prob < DROP_PROBABILITY) {
                    board[i][j] = '*';
                }
            }
        }
    }

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            printf("%c", board[i][j]);
        }
        printf("\n");
    }

    return 0;
}