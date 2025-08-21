//Falcon2-11B DATASET v1.0 Category: Percolation Simulator ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main(int argc, char *argv[]) {
    int board[200][200]; // create a 200x200 2D array to represent the board
    for (int i = 0; i < 200; i++) {
        for (int j = 0; j < 200; j++) {
            board[i][j] = 0; // initialize all cells to closed (0)
        }
    }

    srand(time(NULL)); // seed random number generator for simulation

    // simulate percolation process
    int occupied_neighbors = 0; // initialize counter for occupied neighbors
    int num_open_neighbors = 0; // initialize counter for open neighbors
    int num_closed_neighbors = 0; // initialize counter for closed neighbors

    int num_iterations = 1000000; // number of iterations to simulate

    for (int i = 0; i < num_iterations; i++) {
        int x = rand() % 200; // randomly choose a cell position
        int y = rand() % 200; // randomly choose a cell position

        // check if the current cell is open (1) or closed (0)
        if (board[x][y] == 0) {
            // randomly flip the current cell state
            if (rand() % 2 == 0) {
                board[x][y] = 1; // open cell
            } else {
                board[x][y] = 0; // closed cell
            }

            // check for connected open neighbors
            for (int dx = -1; dx <= 1; dx++) {
                for (int dy = -1; dy <= 1; dy++) {
                    if (dx == 0 && dy == 0) {
                        continue;
                    }
                    int new_x = x + dx;
                    int new_y = y + dy;

                    if (new_x >= 0 && new_x < 200 && new_y >= 0 && new_y < 200) {
                        if (board[new_x][new_y] == 1) {
                            occupied_neighbors++;
                        } else {
                            num_open_neighbors++;
                        }
                    }
                }
            }

            // check for connected closed neighbors
            for (int dx = -1; dx <= 1; dx++) {
                for (int dy = -1; dy <= 1; dy++) {
                    if (dx == 0 && dy == 0) {
                        continue;
                    }
                    int new_x = x + dx;
                    int new_y = y + dy;

                    if (new_x >= 0 && new_x < 200 && new_y >= 0 && new_y < 200) {
                        if (board[new_x][new_y] == 0) {
                            num_closed_neighbors++;
                        }
                    }
                }
            }
        }
    }

    // print the final board state
    printf("Final board state:\n");
    for (int i = 0; i < 200; i++) {
        for (int j = 0; j < 200; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }

    // calculate and print statistics
    printf("Occupied neighbors: %d\n", occupied_neighbors);
    printf("Open neighbors: %d\n", num_open_neighbors);
    printf("Closed neighbors: %d\n", num_closed_neighbors);

    return 0;
}