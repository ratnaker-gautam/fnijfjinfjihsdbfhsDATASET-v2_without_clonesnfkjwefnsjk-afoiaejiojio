//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

// Define the board size
#define WIDTH 80
#define HEIGHT 25

// Define the possible states of a cell
#define DEAD 0
#define ALIVE 1

// Define the number of neighbors to check for each cell
#define NUM_NEIGHBORS 8

// Create a type to represent the game board
typedef struct {
    int cells[WIDTH][HEIGHT];
} game_board;

// Create a function to initialize the game board with random values
void initialize_board(game_board *board) {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            board->cells[i][j] = rand() % 2;
        }
    }
}

// Create a function to print the game board to the console
void print_board(game_board *board) {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            printf("%c", board->cells[i][j] == DEAD ? ' ' : '*');
        }
        printf("\n");
    }
}

// Create a function to count the number of living neighbors for a given cell
int count_neighbors(game_board *board, int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0) {
                continue;
            }
            if (x + i >= 0 && x + i < WIDTH && y + j >= 0 && y + j < HEIGHT) {
                count += board->cells[x + i][y + j];
            }
        }
    }
    return count;
}

// Create a function to update the state of a given cell based on the number of living neighbors
int update_cell(game_board *board, int x, int y) {
    int neighbors = count_neighbors(board, x, y);
    if (board->cells[x][y] == DEAD) {
        return neighbors == 3;
    } else {
        return neighbors == 2 || neighbors == 3;
    }
}

// Create a function to update the state of the entire game board
void update_board(game_board *board) {
    game_board new_board;
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            new_board.cells[i][j] = update_cell(board, i, j);
        }
    }
    *board = new_board;
}

// Create a function to run the game of life for a given number of generations
void run_game_of_life(game_board *board, int generations) {
    for (int i = 0; i < generations; i++) {
        update_board(board);
        print_board(board);
        printf("\n");
    }
}

// Create a main function to run the game
int main() {
    game_board board;
    initialize_board(&board);
    run_game_of_life(&board, 10);
    return 0;
}