//LLAMA2-13B DATASET v1.0 Category: Table Game ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 10
#define COLS 10

// Structure to represent a table cell
typedef struct {
    char symbol; // Symbol in the cell (either 'X' or 'O')
    int value;  // Value of the cell (0 for empty, 1 for X, 2 for O)
} Cell;

// Structure to represent the table
typedef struct {
    Cell cells[ROWS][COLS]; // Two-dimensional array of cells
    int turn; // Current player's turn (either 1 for X or 2 for O)
} Table;

// Function to print the table
void print_table(Table *table) {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            printf("%c%c", table->cells[i][j].symbol, (j < table->cells[i][j].value ? " " : "\n"));
        }
        printf("\n");
    }
}

// Function to get a random cell to place the marker
Cell *get_random_cell(Table *table) {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (table->cells[i][j].value == 0) {
                return &table->cells[i][j];
            }
        }
    }
    return NULL;
}

// Function to place a marker in a random cell
void place_marker(Table *table) {
    Cell *cell = get_random_cell(table);
    if (cell != NULL) {
        cell->symbol = (table->turn % 2) ? 'X' : 'O';
        cell->value = table->turn;
    }
}

// Function to check if a player has won
int check_win(Table *table) {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (table->cells[i][j].value == table->turn) {
                return 1; // Player has won
            }
        }
    }
    for (i = 0; i < ROWS; i++) {
        if (table->cells[i][0].value == table->cells[i][COLS-1].value) {
            return 1; // Player has won
        }
    }
    for (i = 0; i < COLS; i++) {
        if (table->cells[0][i].value == table->cells[ROWS-1][i].value) {
            return 1; // Player has won
        }
    }
    return 0; // No one has won
}

// Function to play a game
void play_game(Table *table) {
    int turn = table->turn;
    place_marker(table);
    if (check_win(table)) {
        printf("Game over! Player %d won.\n", turn);
    } else {
        printf("Game ongoing...\n");
    }
    table->turn = (table->turn % 2) ? 2 : 1; // Switch player
}

int main() {
    srand(time(NULL)); // Initialize random number generator
    Table table;
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            table.cells[i][j].value = 0; // Initialize all cells as empty
        }
    }
    table.turn = 1; // Start with player 1 (X)
    play_game(&table);
    return 0;
}