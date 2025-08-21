//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define NUM_ROWS 20
#define NUM_COLS 20

typedef struct {
    int row;
    int col;
} Cell;

int main() {
    // Initialize the random seed
    srand(time(NULL));

    // Create the game board
    bool game_board[NUM_ROWS][NUM_COLS];

    // Initialize the game board with random values
    for (int i = 0; i < NUM_ROWS; i++) {
        for (int j = 0; j < NUM_COLS; j++) {
            game_board[i][j] = rand() % 2;
        }
    }

    // Create an array to store the cells that need to be updated
    Cell cells_to_update[NUM_ROWS * NUM_COLS];
    int num_cells_to_update = 0;

    // Create an array to store the cells that have been updated
    Cell updated_cells[NUM_ROWS * NUM_COLS];
    int num_updated_cells = 0;

    // Define the update rules
    bool update_rules[8][8] = {
        {false, false, false, false, false, false, false, false},
        {false, false, false, true, false, false, false, false},
        {false, false, true, true, true, false, false, false},
        {false, true, true, true, true, true, false, false},
        {false, false, true, true, true, false, false, false},
        {false, false, false, true, false, false, false, false},
        {false, false, false, false, false, false, false, false},
        {false, false, false, false, false, false, false, false}
    };

    // The main game loop
    while (true) {

        // Process any pending updates
        for (int i = 0; i < num_cells_to_update; i++) {
            Cell cell = cells_to_update[i];
            bool new_value = update_rules[cell.row][cell.col];
            game_board[cell.row][cell.col] = new_value;
            updated_cells[num_updated_cells++] = cell;
        }
        num_cells_to_update = 0;

        // Scan the game board and look for cells that need to be updated
        for (int i = 0; i < NUM_ROWS; i++) {
            for (int j = 0; j < NUM_COLS; j++) {
                Cell cell = {i, j};
                int num_neighbors = 0;
                for (int di = -1; di <= 1; di++) {
                    for (int dj = -1; dj <= 1; dj++) {
                        int ii = i + di;
                        int jj = j + dj;
                        if (ii < 0 || ii >= NUM_ROWS || jj < 0 || jj >= NUM_COLS) {
                            continue;
                        }
                        if (game_board[ii][jj]) {
                            num_neighbors++;
                        }
                    }
                }
                if (game_board[i][j]) {
                    if (num_neighbors < 2 || num_neighbors > 3) {
                        cells_to_update[num_cells_to_update++] = cell;
                    }
                } else {
                    if (num_neighbors == 3) {
                        cells_to_update[num_cells_to_update++] = cell;
                    }
                }
            }
        }

        // Clear the updated cells array
        num_updated_cells = 0;

        // Display the game board
        printf("\n");
        for (int i = 0; i < NUM_ROWS; i++) {
            for (int j = 0; j < NUM_COLS; j++) {
                printf("%c", game_board[i][j] ? '#' : ' ');
            }
            printf("\n");
        }
    }

    return 0;
}