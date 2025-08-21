//Code Llama-13B DATASET v1.0 Category: Game of Life ; Style: interoperable
/*
 * game_of_life.c
 *
 * A simple implementation of Conway's Game of Life in C.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the width and height of the game board
#define WIDTH 80
#define HEIGHT 25

// Define the number of generations to simulate
#define GENERATIONS 100

// Define the possible states of a cell
enum cell_state {
    ALIVE,
    DEAD
};

// Define a structure to represent a cell
struct cell {
    enum cell_state state;
};

// Define a structure to represent the game board
struct game_board {
    struct cell cells[HEIGHT][WIDTH];
};

// Initialize the game board with random cells
void init_game_board(struct game_board *board) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            board->cells[i][j].state = rand() % 2 ? ALIVE : DEAD;
        }
    }
}

// Print the game board to the console
void print_game_board(struct game_board *board) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", board->cells[i][j].state == ALIVE ? '*' : ' ');
        }
        printf("\n");
    }
}

// Count the number of living neighbors of a cell
int count_living_neighbors(struct game_board *board, int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0) {
                continue;
            }
            if (board->cells[x+i][y+j].state == ALIVE) {
                count++;
            }
        }
    }
    return count;
}

// Update the state of a cell based on its neighbors
void update_cell(struct game_board *board, int x, int y) {
    int living_neighbors = count_living_neighbors(board, x, y);
    if (board->cells[x][y].state == ALIVE) {
        if (living_neighbors < 2 || living_neighbors > 3) {
            board->cells[x][y].state = DEAD;
        }
    } else {
        if (living_neighbors == 3) {
            board->cells[x][y].state = ALIVE;
        }
    }
}

// Update the game board by iterating over each cell
void update_game_board(struct game_board *board) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            update_cell(board, i, j);
        }
    }
}

int main() {
    // Initialize the game board
    struct game_board board;
    init_game_board(&board);

    // Print the initial state of the game board
    printf("Initial state:\n");
    print_game_board(&board);

    // Simulate the game of life for a certain number of generations
    for (int i = 0; i < GENERATIONS; i++) {
        update_game_board(&board);
        printf("\nGeneration %d:\n", i+1);
        print_game_board(&board);
    }

    return 0;
}