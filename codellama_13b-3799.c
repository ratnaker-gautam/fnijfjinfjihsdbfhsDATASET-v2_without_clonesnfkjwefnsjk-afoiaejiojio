//Code Llama-13B DATASET v1.0 Category: Table Game ; Style: light-weight
// Table Game Example Program

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROWS 5
#define MAX_COLS 5

// Function to initialize the table
void init_table(int table[MAX_ROWS][MAX_COLS]) {
    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            table[i][j] = 0;
        }
    }
}

// Function to print the table
void print_table(int table[MAX_ROWS][MAX_COLS]) {
    printf("  ");
    for (int j = 0; j < MAX_COLS; j++) {
        printf("%c ", 'A' + j);
    }
    printf("\n");
    for (int i = 0; i < MAX_ROWS; i++) {
        printf("%c ", 'A' + i);
        for (int j = 0; j < MAX_COLS; j++) {
            printf("%2d ", table[i][j]);
        }
        printf("\n");
    }
}

// Function to place a token in a random position on the table
void place_token(int table[MAX_ROWS][MAX_COLS]) {
    int row, col;
    do {
        row = rand() % MAX_ROWS;
        col = rand() % MAX_COLS;
    } while (table[row][col] != 0);
    table[row][col] = 1;
}

// Function to check if a token is placed in a winning position
int check_win(int table[MAX_ROWS][MAX_COLS]) {
    // Check rows
    for (int i = 0; i < MAX_ROWS; i++) {
        int count = 0;
        for (int j = 0; j < MAX_COLS; j++) {
            if (table[i][j] == 1) {
                count++;
            }
        }
        if (count == MAX_COLS) {
            return 1;
        }
    }
    // Check columns
    for (int j = 0; j < MAX_COLS; j++) {
        int count = 0;
        for (int i = 0; i < MAX_ROWS; i++) {
            if (table[i][j] == 1) {
                count++;
            }
        }
        if (count == MAX_ROWS) {
            return 1;
        }
    }
    // Check diagonals
    int count = 0;
    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            if (table[i][j] == 1) {
                count++;
            }
        }
    }
    if (count == MAX_ROWS) {
        return 1;
    }
    return 0;
}

int main() {
    // Initialize the table
    int table[MAX_ROWS][MAX_COLS];
    init_table(table);
    // Place tokens randomly
    for (int i = 0; i < MAX_ROWS; i++) {
        place_token(table);
    }
    // Check for a winner
    if (check_win(table)) {
        printf("Player 1 wins!\n");
    } else {
        printf("Player 2 wins!\n");
    }
    // Print the table
    print_table(table);
    return 0;
}