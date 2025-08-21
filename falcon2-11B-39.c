//Falcon2-11B DATASET v1.0 Category: Game of Life ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Constants
#define BOARD_SIZE 30
#define CELL_SIZE 5
#define NUM_CELLS (BOARD_SIZE * BOARD_SIZE)
#define NUM_FRAMES 30
#define FRAME_DELAY 500

// Global variables
int board[NUM_CELLS];
int frame_count = 0;

// Seed the random number generator
void seed_random() {
    srand(time(NULL));
}

// Print the board
void print_board() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c", (board[i * BOARD_SIZE + j]? '#' : '.'));
        }
        printf("\n");
    }
    printf("\n");
}

// Generate a random board
void generate_board() {
    for (int i = 0; i < NUM_CELLS; i++) {
        board[i] = rand() % 2;
    }
}

// Update the board
void update_board() {
    for (int i = 0; i < NUM_CELLS; i++) {
        int num_neighbors = 0;

        for (int j = -1; j <= 1; j++) {
            for (int k = -1; k <= 1; k++) {
                if (i + j * CELL_SIZE >= 0 && i + j * CELL_SIZE < BOARD_SIZE &&
                    i + k * CELL_SIZE >= 0 && i + k * CELL_SIZE < BOARD_SIZE) {
                    num_neighbors += board[(i + j * CELL_SIZE + k * CELL_SIZE) * BOARD_SIZE];
                }
            }
        }

        if (board[i] == 1 && (num_neighbors == 2 || num_neighbors == 3)) {
            board[i] = 1;
        } else if (board[i] == 0 && (num_neighbors == 3)) {
            board[i] = 1;
        }
    }
}

// Start the program
int main() {
    seed_random();
    generate_board();
    print_board();

    for (int i = 0; i < NUM_FRAMES; i++) {
        update_board();
        print_board();

        if (i % FRAME_DELAY == 0) {
            usleep(FRAME_DELAY * 1000);
        }
    }

    return 0;
}