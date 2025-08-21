//GPT-4o-mini DATASET v1.0 Category: Memory Game ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define GRID_SIZE 4 // 4x4 grid
#define MAX_CARDS (GRID_SIZE * GRID_SIZE)

// Function prototypes
void initialize_grid(int grid[GRID_SIZE][GRID_SIZE]);
void shuffle_cards(int grid[GRID_SIZE][GRID_SIZE]);
void print_grid(int grid[GRID_SIZE][GRID_SIZE], bool revealed[GRID_SIZE][GRID_SIZE]);
bool reveal_card(int grid[GRID_SIZE][GRID_SIZE], bool revealed[GRID_SIZE][GRID_SIZE], int row, int col);
bool check_match(int first_row, int first_col, int second_row, int second_col, int grid[GRID_SIZE][GRID_SIZE]);
bool is_game_over(bool revealed[GRID_SIZE][GRID_SIZE]);

int main() {
    int grid[GRID_SIZE][GRID_SIZE];
    bool revealed[GRID_SIZE][GRID_SIZE] = {false};
    int first_card[2], second_card[2];
    int first_row, first_col, second_row, second_col, matches_found = 0;

    // Initialize and shuffle the grid
    initialize_grid(grid);
    shuffle_cards(grid);

    // Main game loop
    while (!is_game_over(revealed)) {
        print_grid(grid, revealed);
        
        // Get first card selection
        printf("Select the first card (row and column): ");
        scanf("%d %d", &first_row, &first_col);
        if (!reveal_card(grid, revealed, first_row, first_col)) {
            printf("Invalid selection! Try Again.\n");
            continue;   
        }
        
        // Get second card selection
        print_grid(grid, revealed);
        printf("Select the second card (row and column): ");
        scanf("%d %d", &second_row, &second_col);
        if (!reveal_card(grid, revealed, second_row, second_col)) {
            printf("Invalid selection! Try Again.\n");
            revealed[first_row][first_col] = false; // Hide first card again
            continue;   
        }

        // Check for match
        if (check_match(first_row, first_col, second_row, second_col, grid)) {
            printf("It's a match!\n");
            revealed[first_row][first_col] = true;
            revealed[second_row][second_col] = true;
            matches_found++;
        } else {
            printf("Not a match. Try again.\n");
            revealed[first_row][first_col] = false; // Hide first card again
            revealed[second_row][second_col] = false; // Hide second card again
        }
    }

    // Game over
    printf("Congratulations! You've matched all cards!\n");
    return 0;
}

// Initialize the grid with pairs of numbers
void initialize_grid(int grid[GRID_SIZE][GRID_SIZE]) {
    int num_pairs = (GRID_SIZE * GRID_SIZE) / 2;
    int card_value = 1;

    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j] = 0; // Initialize to zero
        }
    }

    for (int i = 0; i < num_pairs; i++) {
        int pair_count = 0;
        while (pair_count < 2) {
            int row = rand() % GRID_SIZE;
            int col = rand() % GRID_SIZE;
            if (grid[row][col] == 0) { // Empty space
                grid[row][col] = card_value; 
                pair_count++;
            }
        }
        card_value++; // Move to next card value
    }
}

// Shuffle the cards in the grid
void shuffle_cards(int grid[GRID_SIZE][GRID_SIZE]) {
    srand(time(NULL)); // Seed for randomness
    for (int i = 0; i < MAX_CARDS; i++) {
        int r1 = rand() % GRID_SIZE;
        int c1 = rand() % GRID_SIZE;
        int r2 = rand() % GRID_SIZE;
        int c2 = rand() % GRID_SIZE;

        // Swap the cards
        int temp = grid[r1][c1];
        grid[r1][c1] = grid[r2][c2];
        grid[r2][c2] = temp;
    }
}

// Print the current state of the grid
void print_grid(int grid[GRID_SIZE][GRID_SIZE], bool revealed[GRID_SIZE][GRID_SIZE]) {
    printf("\nCurrent Grid:\n");
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            if (revealed[i][j]) {
                printf("%2d ", grid[i][j]); // Show card
            } else {
                printf(" X "); // Hide card
            }
        }
        printf("\n");
    }
}

// Reveals a card if the selection is valid
bool reveal_card(int grid[GRID_SIZE][GRID_SIZE], bool revealed[GRID_SIZE][GRID_SIZE], int row, int col) {
    if (row < 0 || row >= GRID_SIZE || col < 0 || col >= GRID_SIZE) {
        return false; // Out of bounds
    }
    if (revealed[row][col]) {
        return false; // Card already revealed
    }
    return true;
}

// Check if two revealed cards match
bool check_match(int first_row, int first_col, int second_row, int second_col, int grid[GRID_SIZE][GRID_SIZE]) {
    return grid[first_row][first_col] == grid[second_row][second_col];
}

// Check if the game is over (all cards matched)
bool is_game_over(bool revealed[GRID_SIZE][GRID_SIZE]) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            if (!revealed[i][j]) {
                return false; // Found at least one unrevealed card
            }
        }
    }
    return true; // All cards matched
}