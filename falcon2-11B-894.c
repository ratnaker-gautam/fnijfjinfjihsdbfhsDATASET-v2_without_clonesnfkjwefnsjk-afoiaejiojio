//Falcon2-11B DATASET v1.0 Category: Percolation Simulator ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 20
#define PROBABILITY 0.5

int main() {
    int board[BOARD_SIZE][BOARD_SIZE];
    int open_neighbors[BOARD_SIZE][BOARD_SIZE];
    int open_count = 0;
    int open_index[BOARD_SIZE][BOARD_SIZE];
    int open_index_count = 0;
    int random_seed = time(NULL);

    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board[i][j] = rand() % 2;
            open_neighbors[i][j] = 0;
        }
    }

    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j] == 0) {
                open_index[open_index_count][0] = i;
                open_index[open_index_count][1] = j;
                open_index_count++;
            }
        }
    }

    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j] == 1) {
                for (int k = -1; k <= 1; k += 2) {
                    for (int l = -1; l <= 1; l += 2) {
                        if (i + k >= 0 && i + k < BOARD_SIZE && j + l >= 0 && j + l < BOARD_SIZE) {
                            open_neighbors[i][j] += board[i + k][j + l];
                        }
                    }
                }
            }
        }
    }

    int num_open = 0;
    int num_closed = 0;

    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j] == 1) {
                num_open++;
            } else {
                num_closed++;
            }
        }
    }

    int num_iterations = 0;
    int percolation_threshold = (int) ceil(BOARD_SIZE * PROBABILITY);

    while (num_open < percolation_threshold && num_closed < BOARD_SIZE - percolation_threshold) {
        num_iterations++;

        for (int i = 0; i < BOARD_SIZE; i++) {
            for (int j = 0; j < BOARD_SIZE; j++) {
                if (board[i][j] == 0 && open_neighbors[i][j] >= BOARD_SIZE - num_closed) {
                    board[i][j] = 1;
                    open_count++;
                    if (open_index[open_index_count][0] == i && open_index[open_index_count][1] == j) {
                        open_index_count++;
                    }
                }
            }
        }

        for (int i = 0; i < BOARD_SIZE; i++) {
            for (int j = 0; j < BOARD_SIZE; j++) {
                if (board[i][j] == 1 && open_neighbors[i][j] == 0) {
                    board[i][j] = 0;
                    num_closed++;
                }
            }
        }
    }

    printf("Percolation Simulator\n");
    printf("Number of Iterations: %d\n", num_iterations);
    printf("Percolation Threshold: %d\n", percolation_threshold);
    printf("Number of Open Sites: %d\n", num_open);
    printf("Number of Closed Sites: %d\n", num_closed);
    printf("Percolation Probability: %f\n", (double) num_open / BOARD_SIZE);

    return 0;
}