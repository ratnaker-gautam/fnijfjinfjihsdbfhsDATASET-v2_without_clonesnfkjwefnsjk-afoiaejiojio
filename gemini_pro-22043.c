//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define WIDTH 80
#define HEIGHT 25

int main(void) {
    // Create a 2D array to represent the game board
    bool board[HEIGHT][WIDTH];

    // Initialize the game board with random values
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            board[i][j] = rand() % 2;
        }
    }

    // Print the initial game board
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", board[i][j] ? '#' : ' ');
        }
        printf("\n");
    }

    // Loop through the game board and apply the rules of Conway's Game of Life
    while (true) {
        // Create a temporary array to store the next generation of the game board
        bool nextGen[HEIGHT][WIDTH];

        // Calculate the number of alive neighbors for each cell in the game board
        for (int i = 0; i < HEIGHT; i++) {
            for (int j = 0; j < WIDTH; j++) {
                int numAliveNeighbors = 0;
                for (int ii = -1; ii <= 1; ii++) {
                    for (int jj = -1; jj <= 1; jj++) {
                        if (ii == 0 && jj == 0) {
                            continue;
                        }
                        int neighborI = (i + ii + HEIGHT) % HEIGHT;
                        int neighborJ = (j + jj + WIDTH) % WIDTH;
                        numAliveNeighbors += board[neighborI][neighborJ];
                    }
                }

                // Apply the rules of Conway's Game of Life
                if (board[i][j]) {
                    nextGen[i][j] = numAliveNeighbors == 2 || numAliveNeighbors == 3;
                } else {
                    nextGen[i][j] = numAliveNeighbors == 3;
                }
            }
        }

        // Copy the temporary array to the game board
        for (int i = 0; i < HEIGHT; i++) {
            for (int j = 0; j < WIDTH; j++) {
                board[i][j] = nextGen[i][j];
            }
        }

        // Print the next generation of the game board
        for (int i = 0; i < HEIGHT; i++) {
            for (int j = 0; j < WIDTH; j++) {
                printf("%c", board[i][j] ? '#' : ' ');
            }
            printf("\n");
        }

        // Sleep for 100 milliseconds to slow down the simulation
        usleep(100000);
    }

    return 0;
}