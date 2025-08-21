//Code Llama-13B DATASET v1.0 Category: Game of Life ; Style: beginner-friendly
/*
 * Game of Life in C
 *
 * Created by [Your Name]
 * Date: [Date]
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 10
#define HEIGHT 10

// Define the game state as a 2D array
int game_state[HEIGHT][WIDTH];

// Define the game rules as a function
void game_rules(int x, int y) {
    // Check if the cell is alive or dead
    if (game_state[y][x] == 1) {
        // If alive, count the number of alive neighbors
        int alive_neighbors = 0;
        for (int dy = -1; dy <= 1; dy++) {
            for (int dx = -1; dx <= 1; dx++) {
                if (dy == 0 && dx == 0) continue;
                if (game_state[y + dy][x + dx] == 1) alive_neighbors++;
            }
        }

        // If the number of alive neighbors is 2 or 3, keep the cell alive
        if (alive_neighbors == 2 || alive_neighbors == 3) {
            game_state[y][x] = 1;
        } else {
            game_state[y][x] = 0;
        }
    } else {
        // If dead, check if the cell has 3 alive neighbors
        int alive_neighbors = 0;
        for (int dy = -1; dy <= 1; dy++) {
            for (int dx = -1; dx <= 1; dx++) {
                if (dy == 0 && dx == 0) continue;
                if (game_state[y + dy][x + dx] == 1) alive_neighbors++;
            }
        }

        // If the number of alive neighbors is 3, bring the cell back to life
        if (alive_neighbors == 3) {
            game_state[y][x] = 1;
        }
    }
}

// Initialize the game state
void init_game_state() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            game_state[y][x] = 0;
        }
    }
}

// Print the game state
void print_game_state() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (game_state[y][x] == 1) {
                printf("O");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

int main() {
    // Initialize the game state
    init_game_state();

    // Set the initial state of the game
    game_state[4][4] = 1;
    game_state[4][5] = 1;
    game_state[4][6] = 1;
    game_state[5][4] = 1;
    game_state[5][6] = 1;
    game_state[6][4] = 1;
    game_state[6][5] = 1;
    game_state[6][6] = 1;

    // Print the initial state of the game
    print_game_state();

    // Apply the game rules for 10 generations
    for (int i = 0; i < 10; i++) {
        for (int y = 0; y < HEIGHT; y++) {
            for (int x = 0; x < WIDTH; x++) {
                game_rules(x, y);
            }
        }
        print_game_state();
    }

    return 0;
}