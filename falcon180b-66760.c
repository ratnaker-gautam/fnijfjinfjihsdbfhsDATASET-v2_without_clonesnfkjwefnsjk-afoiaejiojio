//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define ROWS 30
#define COLS 80
#define POPULATION 100
#define NUM_NEIGHBORS 8

// Define the game board
char board[ROWS][COLS];

// Define the current state of the game
int population = POPULATION;
int num_generations = 0;

// Define the rules of the game
void apply_rules(int x, int y) {
    int num_live_neighbors = 0;
    int i, j;

    // Count the number of live neighbors
    for (i = -1; i <= 1; i++) {
        for (j = -1; j <= 1; j++) {
            if (i == 0 && j == 0) continue; // Skip the center cell
            int neighbor_x = x + i;
            int neighbor_y = y + j;
            if (neighbor_x >= 0 && neighbor_x < ROWS && neighbor_y >= 0 && neighbor_y < COLS) {
                if (board[neighbor_x][neighbor_y] == 1) {
                    num_live_neighbors++;
                }
            }
        }
    }

    // Apply the rules
    if (board[x][y] == 1 && (num_live_neighbors < 2 || num_live_neighbors > 3)) {
        board[x][y] = 0;
    } else if (board[x][y] == 0 && num_live_neighbors == 3) {
        board[x][y] = 1;
        population++;
    }
}

// Initialize the game board
void initialize_board() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            board[i][j] = 0;
        }
    }
}

// Print the game board
void print_board() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (board[i][j] == 1) {
                printf("*");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

// Play the game
void play_game() {
    int i, j;
    while (population > 0) {
        // Apply the rules to each cell
        for (i = 0; i < ROWS; i++) {
            for (j = 0; j < COLS; j++) {
                apply_rules(i, j);
            }
        }

        // Print the game board
        printf("Generation %d\n", num_generations);
        print_board();

        // Wait for the user to press enter
        printf("Press enter to continue...\n");
        fflush(stdout);
        getchar();

        // Advance to the next generation
        num_generations++;
    }
}

// Main function
int main() {
    srand(time(NULL));

    // Initialize the game board
    initialize_board();

    // Play the game
    play_game();

    return 0;
}