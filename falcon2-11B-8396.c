//Falcon2-11B DATASET v1.0 Category: Percolation Simulator ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    // Initialize array
    int board[100][100];
    for (int i = 0; i < 100; i++) {
        for (int j = 0; j < 100; j++) {
            board[i][j] = 0;
        }
    }

    // Set up random seed for random number generation
    srand(time(NULL));

    // Set up water level
    int waterLevel = 10;

    // Initialize board state
    int boardState = 0;

    // Percolation simulation loop
    while (waterLevel > 0) {
        // Generate random numbers
        int random1 = rand() % 100;
        int random2 = rand() % 100;

        // Check if water can percolate
        if (board[random1][random2] == 0 && random1!= 99 && random2!= 99) {
            // Water percolates
            board[random1][random2] = 1;
            waterLevel--;
        } else {
            // Water cannot percolate
            boardState++;
        }

        // Print current board state
        for (int i = 0; i < 100; i++) {
            for (int j = 0; j < 100; j++) {
                printf("%d ", board[i][j]);
            }
            printf("\n");
        }
        printf("Board state: %d\n", boardState);
    }

    // Print final board state
    for (int i = 0; i < 100; i++) {
        for (int j = 0; j < 100; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }

    return 0;
}