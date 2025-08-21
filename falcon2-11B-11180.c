//Falcon2-11B DATASET v1.0 Category: Percolation Simulator ; Style: irregular
#include<stdio.h>
#include<stdlib.h>
#include<time.h>
#define MAX_ROWS 100
#define MAX_COLS 100
#define MARGIN 1

int board[MAX_ROWS][MAX_COLS];
int num_occupied[MAX_ROWS][MAX_COLS];
int num_open[MAX_ROWS][MAX_COLS];
int num_neighbours[MAX_ROWS][MAX_COLS];

int main() {
    srand(time(NULL));
    int num_iterations = 1000000;
    int row, col;

    // Initialize the board
    for(row = 0; row < MAX_ROWS; row++) {
        for(col = 0; col < MAX_COLS; col++) {
            board[row][col] = rand() % 2 + 1; // random number 1 or 0
            num_open[row][col] = 0; // number of open neighbours
            num_occupied[row][col] = 0; // number of occupied neighbours
            num_neighbours[row][col] = 0; // number of neighbours
        }
    }

    // Percolation simulation
    for(int i = 0; i < num_iterations; i++) {
        int r1, c1, r2, c2;

        // Select a random site
        do {
            r1 = rand() % MAX_ROWS;
            c1 = rand() % MAX_COLS;
        } while(board[r1][c1] == 0);

        // Select a random site on the boundary
        do {
            r2 = rand() % MAX_ROWS;
            c2 = rand() % MAX_COLS;
        } while((r2 == r1 || c2 == c1) && board[r2][c2] == 0);

        // Check if site is connected
        if(board[r1][c1] == 0 && board[r2][c2] == 1) {
            board[r1][c1] = 1; // Open site
            num_occupied[r1][c1]++; // Increase number of occupied neighbours
            num_open[r1][c1]--; // Decrease number of open neighbours
            num_neighbours[r1][c1]++; // Increase number of neighbours
            if(num_neighbours[r1][c1] == 2) {
                board[r2][c2] = 1; // Open site
                num_occupied[r2][c2]++; // Increase number of occupied neighbours
                num_open[r2][c2]--; // Decrease number of open neighbours
                num_neighbours[r2][c2]++; // Increase number of neighbours
            }
        }
    }

    // Output the results
    for(row = 0; row < MAX_ROWS; row++) {
        for(col = 0; col < MAX_COLS; col++) {
            printf("%2d ", board[row][col]);
        }
        printf("\n");
    }

    return 0;
}