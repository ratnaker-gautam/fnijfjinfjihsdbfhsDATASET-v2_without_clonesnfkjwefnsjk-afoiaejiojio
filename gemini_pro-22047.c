//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ALIVE 1
#define DEAD 0

// Game board dimensions, displayable board size reduced to 10x10 for ease of viewing
#define BOARD_WIDTH 20
#define BOARD_HEIGHT 20

// Define the game board
int board[BOARD_HEIGHT][BOARD_WIDTH];

// Function to initialize the game board
void init_board() {
    for (int i = 0; i < BOARD_HEIGHT; i++) {
        for (int j = 0; j < BOARD_WIDTH; j++) {
            board[i][j] = DEAD;
        }
    }
}

// Function to print the game board
void print_board() {
    for (int i = 0; i < BOARD_HEIGHT; i++) {
        for (int j = 0; j < BOARD_WIDTH; j++) {
            printf("%c", board[i][j] ? '#' : ' ');
        }
        printf("\n");
    }
}

// Function to update the game board
void update_board() {
    // Initialize a temporary board to store the updated values
    int temp_board[BOARD_HEIGHT][BOARD_WIDTH];

    // Iterate through each cell on the game board
    for (int i = 0; i < BOARD_HEIGHT; i++) {
        for (int j = 0; j < BOARD_WIDTH; j++) {
            // Count the number of living neighbors
            int live_neighbors = 0;
            for (int x = -1; x <= 1; x++) {
                for (int y = -1; y <= 1; y++) {
                    // Skip the current cell
                    if (x == 0 && y == 0) {
                        continue;
                    }
                    // Check if the neighbor is within the bounds of the board
                    if (i + x >= 0 && i + x < BOARD_HEIGHT && j + y >= 0 && j + y < BOARD_WIDTH) {
                        // Increment the count of living neighbors
                        if (board[i + x][j + y] == ALIVE) {
                            live_neighbors++;
                        }
                    }
                }
            }

            // Apply the rules of the Game of Life
            if (board[i][j] == ALIVE) {
                // Any live cell with fewer than two live neighbors dies of isolation.
                // Any live cell with two or three live neighbors survives.
                // Any live cell with more than three live neighbors dies of overcrowding.
                if (live_neighbors < 2 || live_neighbors > 3) {
                    temp_board[i][j] = DEAD;
                } else {
                    temp_board[i][j] = ALIVE;
                }
            } else {
                // Any dead cell with exactly three live neighbors is born.
                if (live_neighbors == 3) {
                    temp_board[i][j] = ALIVE;
                } else {
                    temp_board[i][j] = DEAD;
                }
            }
        }
    }

    // Copy the updated values from the temporary board to the main board
    for (int i = 0; i < BOARD_HEIGHT; i++) {
        for (int j = 0; j < BOARD_WIDTH; j++) {
            board[i][j] = temp_board[i][j];
        }
    }
}

// Function to randomly generate a game board
void generate_random_board() {
    for (int i = 0; i < BOARD_HEIGHT; i++) {
        for (int j = 0; j < BOARD_WIDTH; j++) {
            board[i][j] = rand() % 2;
        }
    }
}

// Function to run the game for a certain number of generations
void run_game(int generations) {
    printf("Initial board:\n");
    print_board();

    for (int i = 0; i < generations; i++) {
        update_board();
        printf("\nGeneration %d:\n", i + 1);
        print_board();
    }
}

int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Initialize the game board
    init_board();

    // Generate a random board
    generate_random_board();

    // Run the game for 10 generations
    run_game(10);

    return 0;
}