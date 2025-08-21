//LLAMA2-13B DATASET v1.0 Category: Table Game ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define TABLE_ROWS 10
#define TABLE_COLS 10

// Structure to represent a table cell
typedef struct {
    int value;
    char symbol;
} cell_t;

// Function to generate a random cell value
int random_cell_value(void) {
    return (int) (rand() % 10) + 1;
}

// Function to generate a random symbol for a cell
char random_symbol(void) {
    switch (rand() % 4) {
        case 0: return 'X';
        case 1: return 'O';
        case 2: return '+';
        case 3: return '-';
    }
}

// Function to print the table
void print_table(cell_t table[TABLE_ROWS][TABLE_COLS]) {
    for (int i = 0; i < TABLE_ROWS; i++) {
        for (int j = 0; j < TABLE_COLS; j++) {
            printf("%c%d", table[i][j].symbol, table[i][j].value);
        }
        printf("\n");
    }
}

// Function to update the table based on user input
void update_table(cell_t table[TABLE_ROWS][TABLE_COLS], int row, int col) {
    if (row < 0 || row >= TABLE_ROWS || col < 0 || col >= TABLE_COLS) {
        printf("Invalid input! Please try again.\n");
        return;
    }

    // Update the value of the cell
    table[row][col].value = random_cell_value();

    // Update the symbol of the cell based on the user input
    if (table[row][col].value == 1) {
        table[row][col].symbol = 'X';
    } else if (table[row][col].value == 2) {
        table[row][col].symbol = 'O';
    } else {
        table[row][col].symbol = '+';
    }
}

int main(void) {
    // Initialize the table
    cell_t table[TABLE_ROWS][TABLE_COLS];
    for (int i = 0; i < TABLE_ROWS; i++) {
        for (int j = 0; j < TABLE_COLS; j++) {
            table[i][j].value = 0;
            table[i][j].symbol = ' ';
        }
    }

    // Print the initial table
    print_table(table);

    // Get the user input for the first row and column
    int row = rand() % TABLE_ROWS;
    int col = rand() % TABLE_COLS;

    // Update the table based on the user input
    update_table(table, row, col);

    // Print the updated table
    print_table(table);

    return 0;
}