//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRID_SIZE 5
#define NUM_BINGO_BALLS 75
#define BINGO_WIN_CALL "BINGO!"

typedef struct {
    int grid[GRID_SIZE][GRID_SIZE];
    int marked_count;
} BingoGrid;

void init_grid(BingoGrid *grid) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid->grid[i][j] = 0;
        }
    }
    grid->marked_count = 0;
}

void print_grid(const BingoGrid *grid) {
    printf("\n");
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            printf("%2d ", grid->grid[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

void generate_random_grid(BingoGrid *grid) {
    int numbers[NUM_BINGO_BALLS];
    for (int i = 0; i < NUM_BINGO_BALLS; i++) {
        numbers[i] = i + 1;
    }

    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            int index = rand() % (NUM_BINGO_BALLS - i * GRID_SIZE - j);
            grid->grid[i][j] = numbers[index];
            numbers[index] = numbers[NUM_BINGO_BALLS - i * GRID_SIZE - j - 1];
        }
    }
}

int check_for_bingo(const BingoGrid *grid) {
    int row_count, col_count, diag_count;

    // Check rows
    for (int i = 0; i < GRID_SIZE; i++) {
        row_count = 0;
        for (int j = 0; j < GRID_SIZE; j++) {
            if (grid->grid[i][j] == 0) {
                row_count++;
            }
        }
        if (row_count == GRID_SIZE) {
            return 1;
        }
    }

    // Check columns
    for (int j = 0; j < GRID_SIZE; j++) {
        col_count = 0;
        for (int i = 0; i < GRID_SIZE; i++) {
            if (grid->grid[i][j] == 0) {
                col_count++;
            }
        }
        if (col_count == GRID_SIZE) {
            return 1;
        }
    }

    // Check diagonals
    diag_count = 0;
    for (int i = 0; i < GRID_SIZE; i++) {
        if (grid->grid[i][i] == 0) {
            diag_count++;
        }
    }
    if (diag_count == GRID_SIZE) {
        return 1;
    }

    diag_count = 0;
    for (int i = 0; i < GRID_SIZE; i++) {
        if (grid->grid[i][GRID_SIZE - i - 1] == 0) {
            diag_count++;
        }
    }
    if (diag_count == GRID_SIZE) {
        return 1;
    }

    return 0;
}

int main() {
    // Set up the random number generator
    srand(time(NULL));

    // Create a bingo grid
    BingoGrid grid;
    init_grid(&grid);

    // Generate a random grid
//    generate_random_grid(&grid);
    grid.grid[2][3] = 0;
    grid.grid[2][4] = 0;
    grid.grid[3][2] = 0;
    grid.grid[3][3] = 0;
    grid.grid[4][2] = 0;
    grid.marked_count = 5;

    // Print the grid
    printf("My Bingo grid:\n");
    print_grid(&grid);

    // Play the game
    int ball_number = 1;
    while (!check_for_bingo(&grid)) {
        // Draw a random ball number
        ball_number = rand() % NUM_BINGO_BALLS + 1;

        // Mark the ball number on the grid
        for (int i = 0; i < GRID_SIZE; i++) {
            for (int j = 0; j < GRID_SIZE; j++) {
                if (grid.grid[i][j] == ball_number) {
                    grid.grid[i][j] = 0;
                    grid.marked_count++;
                    break;
                }
            }
        }

        // Print the grid
        printf("Ball number %d drawn:\n", ball_number);
        print_grid(&grid);

        // Check for bingo
        if (check_for_bingo(&grid)) {
            printf("%s\n", BINGO_WIN_CALL);
            break;
        }
    }

    return 0;
}