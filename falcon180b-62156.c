//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define WIDTH 50
#define HEIGHT 50
#define MAX_ITERATIONS 100

// Define the universe as a 2D array
bool universe[HEIGHT][WIDTH];

// Initialize the universe with random values
void init_universe() {
    srand(time(NULL));
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            universe[i][j] = rand() % 2;
        }
    }
}

// Print the current state of the universe
void print_universe() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (universe[i][j]) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

// Count the number of live neighbors around a cell
int count_live_neighbors(int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if ((i!= 0 || j!= 0) && universe[(y + i + HEIGHT) % HEIGHT][(x + j + WIDTH) % WIDTH]) {
                count++;
            }
        }
    }
    return count;
}

// Iterate the universe and update the cells
void iterate_universe() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int live_neighbors = count_live_neighbors(i, j);
            if (universe[i][j]) {
                if (live_neighbors < 2) {
                    universe[i][j] = false;
                }
            } else {
                if (live_neighbors == 3) {
                    universe[i][j] = true;
                }
            }
        }
    }
}

// Run the game of life simulation
void game_of_life() {
    init_universe();
    int iterations = 0;
    while (iterations < MAX_ITERATIONS) {
        print_universe();
        iterate_universe();
        iterations++;
    }
}

int main() {
    game_of_life();
    return 0;
}