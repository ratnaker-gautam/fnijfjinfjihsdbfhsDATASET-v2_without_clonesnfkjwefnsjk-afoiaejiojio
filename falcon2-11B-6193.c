//Falcon2-11B DATASET v1.0 Category: Percolation Simulator ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int x;
    int y;
} coord_t;

int main() {
    int board[20][20];
    int open_cells = 0;
    int open_neighbors = 0;

    srand(time(NULL));

    for (int i = 0; i < 20; i++) {
        for (int j = 0; j < 20; j++) {
            board[i][j] = rand() % 2 == 0? 1 : 0;
            if (board[i][j] == 1) open_cells++;
        }
    }

    printf("Let the simulation begin!\n");

    for (int i = 0; i < 1000; i++) {
        int open_neighbors_this_iteration = 0;

        for (int x = 0; x < 20; x++) {
            for (int y = 0; y < 20; y++) {
                if (board[x][y] == 1) {
                    int neighbors = 0;
                    for (int dx = -1; dx <= 1; dx++) {
                        for (int dy = -1; dy <= 1; dy++) {
                            if (dx == 0 && dy == 0) continue;
                            int neighbor_x = x + dx;
                            int neighbor_y = y + dy;
                            if (neighbor_x >= 0 && neighbor_x < 20 && neighbor_y >= 0 && neighbor_y < 20 && board[neighbor_x][neighbor_y] == 1) {
                                neighbors++;
                                if (rand() % 100 < 50) {
                                    board[neighbor_x][neighbor_y] = 0;
                                    open_neighbors--;
                                }
                            }
                        }
                    }
                    open_neighbors_this_iteration += neighbors;
                }
            }
        }

        if (open_neighbors_this_iteration > 0) open_neighbors++;

        if (open_neighbors == 0) {
            printf("The percolation process has ended.\n");
            break;
        }

        open_cells = 0;
        for (int x = 0; x < 20; x++) {
            for (int y = 0; y < 20; y++) {
                if (board[x][y] == 1) open_cells++;
            }
        }

        printf("The open cells are: %d\n", open_cells);
    }

    return 0;
}