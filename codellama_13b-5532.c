//Code Llama-13B DATASET v1.0 Category: Game of Life ; Style: all-encompassing
/*
 * Conway's Game of Life
 *
 * This program implements the classic Game of Life, a cellular automaton
 * created by John Conway in 1970.
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 24

// The game state is represented by a 2D array of chars
char game_state[HEIGHT][WIDTH];

// Initialize the game state
void init_game() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            game_state[i][j] = 0;
        }
    }
}

// Print the current game state to the console
void print_game_state() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (game_state[i][j] == 1) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

// Count the number of living neighbors of a given cell
int count_neighbors(int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0) {
                continue;
            }
            int neighbor_x = (x + i + WIDTH) % WIDTH;
            int neighbor_y = (y + j + HEIGHT) % HEIGHT;
            if (game_state[neighbor_y][neighbor_x] == 1) {
                count++;
            }
        }
    }
    return count;
}

// Update the game state by applying the rules of the Game of Life
void update_game() {
    char next_state[HEIGHT][WIDTH];
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int count = count_neighbors(j, i);
            if (game_state[i][j] == 1) {
                if (count < 2 || count > 3) {
                    next_state[i][j] = 0;
                } else {
                    next_state[i][j] = 1;
                }
            } else {
                if (count == 3) {
                    next_state[i][j] = 1;
                } else {
                    next_state[i][j] = 0;
                }
            }
        }
    }
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            game_state[i][j] = next_state[i][j];
        }
    }
}

// Run the game for a certain number of steps
void run_game(int steps) {
    for (int i = 0; i < steps; i++) {
        update_game();
        print_game_state();
    }
}

int main() {
    srand(time(NULL));
    init_game();
    for (int i = 0; i < 10; i++) {
        game_state[i][rand() % WIDTH] = 1;
    }
    run_game(100);
    return 0;
}