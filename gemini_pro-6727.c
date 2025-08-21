//GEMINI-pro DATASET v1.0 Category: Table Game ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define TABLE_SIZE 10
#define MAX_NUMBER 100

// Function to generate a random number between 1 and max
int generate_random_number(int max) {
    return (rand() % max) + 1;
}

// Function to print the table
void print_table(int table[][TABLE_SIZE]) {
    for (int i = 0; i < TABLE_SIZE; i++) {
        for (int j = 0; j < TABLE_SIZE; j++) {
            printf("%d ", table[i][j]);
        }
        printf("\n");
    }
}

// Function to check if the table is complete
int is_table_complete(int table[][TABLE_SIZE]) {
    for (int i = 0; i < TABLE_SIZE; i++) {
        for (int j = 0; j < TABLE_SIZE; j++) {
            if (table[i][j] == 0) {
                return 0;
            }
        }
    }
    return 1;
}

// Function to check if the table is valid
int is_table_valid(int table[][TABLE_SIZE]) {
    // Check if the table is complete
    if (!is_table_complete(table)) {
        return 0;
    }

    // Check if each row contains all the numbers from 1 to TABLE_SIZE
    for (int i = 0; i < TABLE_SIZE; i++) {
        int count[TABLE_SIZE + 1] = {0};
        for (int j = 0; j < TABLE_SIZE; j++) {
            count[table[i][j]]++;
        }
        for (int j = 1; j <= TABLE_SIZE; j++) {
            if (count[j] != 1) {
                return 0;
            }
        }
    }

    // Check if each column contains all the numbers from 1 to TABLE_SIZE
    for (int j = 0; j < TABLE_SIZE; j++) {
        int count[TABLE_SIZE + 1] = {0};
        for (int i = 0; i < TABLE_SIZE; i++) {
            count[table[i][j]]++;
        }
        for (int i = 1; i <= TABLE_SIZE; i++) {
            if (count[i] != 1) {
                return 0;
            }
        }
    }

    // Check if each 3x3 sub-table contains all the numbers from 1 to TABLE_SIZE
    for (int i = 0; i < TABLE_SIZE; i += 3) {
        for (int j = 0; j < TABLE_SIZE; j += 3) {
            int count[TABLE_SIZE + 1] = {0};
            for (int k = i; k < i + 3; k++) {
                for (int l = j; l < j + 3; l++) {
                    count[table[k][l]]++;
                }
            }
            for (int k = 1; k <= TABLE_SIZE; k++) {
                if (count[k] != 1) {
                    return 0;
                }
            }
        }
    }

    return 1;
}

// Function to solve the table
int solve_table(int table[][TABLE_SIZE]) {
    // Check if the table is valid
    if (!is_table_valid(table)) {
        return 0;
    }

    // Check if the table is complete
    if (is_table_complete(table)) {
        return 1;
    }

    // Find the first empty cell
    int i, j;
    for (i = 0; i < TABLE_SIZE; i++) {
        for (j = 0; j < TABLE_SIZE; j++) {
            if (table[i][j] == 0) {
                break;
            }
        }
        if (table[i][j] == 0) {
            break;
        }
    }

    // Try all possible numbers for the empty cell
    for (int number = 1; number <= TABLE_SIZE; number++) {
        // Check if the number is valid for the empty cell
        int valid = 1;
        for (int k = 0; k < TABLE_SIZE; k++) {
            if (table[i][k] == number || table[k][j] == number) {
                valid = 0;
                break;
            }
        }
        for (int k = i / 3 * 3; k < i / 3 * 3 + 3; k++) {
            for (int l = j / 3 * 3; l < j / 3 * 3 + 3; l++) {
                if (table[k][l] == number) {
                    valid = 0;
                    break;
                }
            }
        }

        // If the number is valid, set the empty cell to the number and recursively solve the table
        if (valid) {
            table[i][j] = number;
            if (solve_table(table)) {
                return 1;
            }
            table[i][j] = 0;  // Reset the empty cell to 0 if the recursive call fails
        }
    }

    // If no valid number can be found for the empty cell, return 0 to indicate that the table cannot be solved
    return 0;
}

int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Generate a random table
    int table[TABLE_SIZE][TABLE_SIZE];
    for (int i = 0; i < TABLE_SIZE; i++) {
        for (int j = 0; j < TABLE_SIZE; j++) {
            table[i][j] = generate_random_number(MAX_NUMBER);
        }
    }

    // Print the original table
    printf("Original table:\n");
    print_table(table);

    // Solve the table
    if (solve_table(table)) {
        // Print the solved table
        printf("Solved table:\n");
        print_table(table);
    } else {
        printf("The table cannot be solved.\n");
    }

    return 0;
}