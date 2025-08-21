//Falcon2-11B DATASET v1.0 Category: Percolation Simulator ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 10
#define NEIGHBOUR_COUNT 8

int main() {
    int board[BOARD_SIZE][BOARD_SIZE];
    int open_cells = BOARD_SIZE * BOARD_SIZE;
    int closed_cells = 0;
    int current_cell = 0;
    int random_seed = time(0);

    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board[i][j] = -1;
            closed_cells += 1;
        }
    }

    srand(random_seed);

    for (int i = 0; i < open_cells; i++) {
        int x = rand() % BOARD_SIZE;
        int y = rand() % BOARD_SIZE;

        if (board[x][y] == -1) {
            board[x][y] = 1;
            current_cell = x * BOARD_SIZE + y;

            for (int i = 0; i < NEIGHBOUR_COUNT; i++) {
                int neighbour_x = x + rand() % 2 - 1;
                int neighbour_y = y + rand() % 2 - 1;

                if (neighbour_x >= 0 && neighbour_x < BOARD_SIZE &&
                    neighbour_y >= 0 && neighbour_y < BOARD_SIZE &&
                    board[neighbour_x][neighbour_y] == -1) {
                    board[neighbour_x][neighbour_y] = 1;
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

    return 0;
}