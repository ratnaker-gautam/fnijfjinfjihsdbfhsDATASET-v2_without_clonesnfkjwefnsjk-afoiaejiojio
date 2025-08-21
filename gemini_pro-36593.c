//GEMINI-pro DATASET v1.0 Category: Memory Game ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define GRID_SIZE 4
#define NUM_PAIRS 8

typedef struct {
    int row;
    int col;
} Position;

typedef struct {
    int value;
    int revealed;
} Cell;

Cell grid[GRID_SIZE][GRID_SIZE];

void init_grid() {
    int i, j, k, l;
    int values[NUM_PAIRS * 2];
    Position positions[NUM_PAIRS * 2];

    // Generate random values
    for (i = 0; i < NUM_PAIRS * 2; i++) {
        values[i] = rand() % NUM_PAIRS + 1;
    }

    // Shuffle values
    for (i = 0; i < NUM_PAIRS * 2; i++) {
        j = rand() % (NUM_PAIRS * 2);
        k = values[i];
        values[i] = values[j];
        values[j] = k;
    }

    // Generate random positions
    for (i = 0; i < NUM_PAIRS * 2; i++) {
        positions[i].row = rand() % GRID_SIZE;
        positions[i].col = rand() % GRID_SIZE;
    }

    // Assign values to cells
    for (i = 0; i < GRID_SIZE; i++) {
        for (j = 0; j < GRID_SIZE; j++) {
            for (k = 0; k < NUM_PAIRS * 2; k++) {
                if (positions[k].row == i && positions[k].col == j) {
                    grid[i][j].value = values[k];
                    break;
                }
            }
        }
    }

    // Initialize revealed states
    for (i = 0; i < GRID_SIZE; i++) {
        for (j = 0; j < GRID_SIZE; j++) {
            grid[i][j].revealed = 0;
        }
    }
}

void print_grid() {
    int i, j;

    printf("  ");
    for (i = 0; i < GRID_SIZE; i++) {
        printf("%d ", i);
    }
    printf("\n");

    for (i = 0; i < GRID_SIZE; i++) {
        printf("%d ", i);
        for (j = 0; j < GRID_SIZE; j++) {
            if (grid[i][j].revealed) {
                printf("%d ", grid[i][j].value);
            } else {
                printf("X ");
            }
        }
        printf("\n");
    }
}

int main() {
    int i, j, k, l;
    int first_row, first_col, second_row, second_col;
    int first_value, second_value;

    // Seed random number generator
    srand(time(NULL));

    // Initialize grid
    init_grid();

    // Print initial grid
    print_grid();

    while (1) {
        // Get first cell
        printf("Enter first cell (row, col): ");
        scanf("%d %d", &first_row, &first_col);

        // Get second cell
        printf("Enter second cell (row, col): ");
        scanf("%d %d", &second_row, &second_col);

        // Reveal cells
        grid[first_row][first_col].revealed = 1;
        grid[second_row][second_col].revealed = 1;

        // Get cell values
        first_value = grid[first_row][first_col].value;
        second_value = grid[second_row][second_col].value;

        // Print grid
        print_grid();

        // Check if values match
        if (first_value == second_value) {
            printf("Match!\n");
        } else {
            printf("No match.\n");

            // Hide cells
            grid[first_row][first_col].revealed = 0;
            grid[second_row][second_col].revealed = 0;
        }
    }

    return 0;
}