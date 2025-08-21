//Falcon2-11B DATASET v1.0 Category: Percolation Simulator ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 10
#define NEIGHBOR_COUNT 4

int main() {
    int board[BOARD_SIZE][BOARD_SIZE];
    srand(time(NULL));

    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board[i][j] = rand() % 2 == 0? 1 : 0;
        }
    }

    int total_open_sites = 0;
    int open_sites[BOARD_SIZE][BOARD_SIZE];

    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j] == 1) {
                total_open_sites++;
                open_sites[i][j] = 1;
            }
        }
    }

    int open_sites_count = 0;
    int percolation_threshold = 0;

    while (open_sites_count < total_open_sites * (total_open_sites - 1) / 2) {
        for (int i = 0; i < BOARD_SIZE; i++) {
            for (int j = 0; j < BOARD_SIZE; j++) {
                int neighbors = 0;
                for (int k = -NEIGHBOR_COUNT; k <= NEIGHBOR_COUNT; k++) {
                    int x = i + k;
                    int y = j + k;

                    if (x >= 0 && x < BOARD_SIZE && y >= 0 && y < BOARD_SIZE && board[x][y] == 1) {
                        neighbors++;
                    }
                }

                if (open_sites[i][j] == 1 && neighbors >= 2) {
                    board[i][j] = 1;
                    open_sites[i][j] = 1;
                    open_sites_count++;
                } else if (open_sites[i][j] == 0 && neighbors == 2) {
                    board[i][j] = 1;
                    open_sites[i][j] = 1;
                    open_sites_count++;
                } else if (open_sites[i][j] == 1 && neighbors < 2) {
                    open_sites[i][j] = 0;
                    open_sites_count--;
                }
            }
        }
    }

    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }

    if (open_sites_count >= total_open_sites * (total_open_sites - 1) / 2) {
        percolation_threshold = total_open_sites * (total_open_sites - 1) / 2;
    }

    printf("Percolation threshold: %d\n", percolation_threshold);

    return 0;
}