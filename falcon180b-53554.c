//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 101
#define HEIGHT 51
#define NEIGHBORS 8

int board[HEIGHT][WIDTH];

void init_board() {
    int i, j;
    srand(time(NULL)); // Initialize random seed
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            board[i][j] = rand() % 2; // Initialize with random 0s and 1s
        }
    }
}

void print_board() {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            printf("%d", board[i][j]);
        }
        printf("\n");
    }
}

int count_neighbors(int x, int y) {
    int count = 0;
    int i, j;
    for (i = -1; i <= 1; i++) {
        for (j = -1; j <= 1; j++) {
            if ((i!= 0 || j!= 0) && (x + i >= 0 && x + i < HEIGHT) && (y + j >= 0 && y + j < WIDTH)) {
                count += board[x + i][y + j];
            }
        }
    }
    return count;
}

void next_generation() {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            int neighbors = count_neighbors(i, j);
            if (neighbors < 2) {
                board[i][j] = 0; // Cell dies due to underpopulation
            } else if (neighbors > 3) {
                board[i][j] = 0; // Cell dies due to overpopulation
            } else if (board[i][j] == 1 && (neighbors == 2 || neighbors == 3)) {
                board[i][j] = 1; // Cell survives
            } else if (board[i][j] == 0 && neighbors == 3) {
                board[i][j] = 1; // Cell is born
            }
        }
    }
}

int main() {
    init_board(); // Initialize the board with random 0s and 1s
    int generation = 0;
    while (1) {
        print_board(); // Print the current state of the board
        printf("Generation %d\n", generation++);
        next_generation(); // Calculate the next generation
        usleep(100000); // Pause for a short time to slow down the simulation
    }
    return 0;
}