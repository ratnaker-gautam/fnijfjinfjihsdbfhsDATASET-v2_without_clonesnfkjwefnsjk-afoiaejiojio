//Falcon2-11B DATASET v1.0 Category: Game of Life ; Style: surprised
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 50

int main() {
    int board[BOARD_SIZE][BOARD_SIZE];
    int i, j;

    for (i = 0; i < BOARD_SIZE; i++) {
        for (j = 0; j < BOARD_SIZE; j++) {
            board[i][j] = 1;
        }
    }

    printf("Initial Board:\n");
    for (i = 0; i < BOARD_SIZE; i++) {
        for (j = 0; j < BOARD_SIZE; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }

    for (;;) {
        int next_gen[BOARD_SIZE][BOARD_SIZE];
        int live_neighbors[BOARD_SIZE][BOARD_SIZE];

        for (i = 0; i < BOARD_SIZE; i++) {
            for (j = 0; j < BOARD_SIZE; j++) {
                live_neighbors[i][j] = 0;
            }
        }

        for (i = 0; i < BOARD_SIZE; i++) {
            for (j = 0; j < BOARD_SIZE; j++) {
                int live_neighbors_count = 0;

                if (i > 0 && board[i-1][j] == 1) {
                    live_neighbors_count++;
                }
                if (i < BOARD_SIZE-1 && board[i+1][j] == 1) {
                    live_neighbors_count++;
                }
                if (j > 0 && board[i][j-1] == 1) {
                    live_neighbors_count++;
                }
                if (j < BOARD_SIZE-1 && board[i][j+1] == 1) {
                    live_neighbors_count++;
                }

                if (board[i][j] == 1 && (live_neighbors_count < 2 || live_neighbors_count > 3)) {
                    next_gen[i][j] = 0;
                } else {
                    next_gen[i][j] = 1;
                }

                live_neighbors[i][j] = live_neighbors_count;
            }
        }

        for (i = 0; i < BOARD_SIZE; i++) {
            for (j = 0; j < BOARD_SIZE; j++) {
                board[i][j] = next_gen[i][j];
            }
        }

        printf("Next Generation:\n");
        for (i = 0; i < BOARD_SIZE; i++) {
            for (j = 0; j < BOARD_SIZE; j++) {
                printf("%d ", board[i][j]);
            }
            printf("\n");
        }
    }

    return 0;
}