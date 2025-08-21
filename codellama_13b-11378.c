//Code Llama-13B DATASET v1.0 Category: Game of Life ; Style: authentic
/*
 * game_of_life.c
 *
 * A simple implementation of Conway's Game of Life in C.
 */

#include <stdio.h>
#include <stdlib.h>

#define WIDTH 80
#define HEIGHT 24

// Define the game grid
char grid[HEIGHT][WIDTH];

// Define the game rules
#define NUM_NEIGHBORS 8
#define SURVIVE 3
#define BORN 3

// Define the game states
#define LIVE 1
#define DEAD 0

// Function to initialize the game grid
void init_grid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = DEAD;
        }
    }
}

// Function to print the game grid
void print_grid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c ", grid[i][j] == LIVE ? '*' : ' ');
        }
        printf("\n");
    }
}

// Function to count the number of live neighbors
int count_neighbors(int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0) {
                continue;
            }
            int row = (i + x + WIDTH) % WIDTH;
            int col = (j + y + HEIGHT) % HEIGHT;
            if (grid[row][col] == LIVE) {
                count++;
            }
        }
    }
    return count;
}

// Function to update the game grid
void update_grid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int count = count_neighbors(i, j);
            if (grid[i][j] == LIVE) {
                if (count < SURVIVE || count > BORN) {
                    grid[i][j] = DEAD;
                }
            } else {
                if (count == BORN) {
                    grid[i][j] = LIVE;
                }
            }
        }
    }
}

// Function to run the game
void run_game() {
    init_grid();
    while (1) {
        print_grid();
        update_grid();
        sleep(1);
    }
}

int main() {
    run_game();
    return 0;
}