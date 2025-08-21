//LLAMA2-13B DATASET v1.0 Category: Table Game ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 5
#define COLS 6
#define MIN_VAL 1
#define MAX_VAL 10

// Structure to represent a table cell
typedef struct {
    int value;
    char symbol;
} cell_t;

// Array to store the table cells
cell_t table[ROWS][COLS];

// Function to print the table
void print_table() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            printf("%c%d", table[i][j].symbol, table[i][j].value);
        }
        printf("\n");
    }
}

// Function to initialize the table with random values
void init_table() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            table[i][j].value = rand() % (MAX_VAL - MIN_VAL + 1) + MIN_VAL;
            table[i][j].symbol = '?';
        }
    }
}

// Function to get a cell value
int get_cell_value(int row, int col) {
    if (row < 0 || row >= ROWS || col < 0 || col >= COLS) {
        return -1;
    }
    return table[row][col].value;
}

// Function to set a cell value
void set_cell_value(int row, int col, int value) {
    if (row < 0 || row >= ROWS || col < 0 || col >= COLS) {
        return;
    }
    table[row][col].value = value;
}

// Function to check if a cell is winner
int is_winner(int row, int col) {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        if (table[i][col].value == table[i][col + 1].value &&
                table[i][col].value == table[i + 1][col + 1].value &&
                table[i][col].value == table[i + 1][col].value) {
            return 1;
        }
    }
    for (i = 0; i < COLS; i++) {
        if (table[row][i].value == table[row + 1][i].value &&
                table[row][i].value == table[row + 1][i + 1].value &&
                table[row][i].value == table[row + 1][i + 1].value) {
            return 1;
        }
    }
    return 0;
}

int main() {
    srand(time(NULL));
    init_table();

    while (1) {
        // Print the table
        print_table();

        // Get user input for row and col
        int row, col;
        printf("Enter row and col (0-%d, 0-%d): ", ROWS - 1, COLS - 1);
        scanf("%d%d", &row, &col);

        // Check if the cell is valid
        if (row < 0 || row >= ROWS || col < 0 || col >= COLS) {
            printf("Invalid cell\n");
            continue;
        }

        // Set the cell value
        set_cell_value(row, col, get_cell_value(row, col) * 2);

        // Check if the cell is a winner
        if (is_winner(row, col)) {
            printf("Congratulations! You won! \n");
            break;
        }
    }

    return 0;
}