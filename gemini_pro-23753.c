//GEMINI-pro DATASET v1.0 Category: Table Game ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 5
#define COLS 5
#define MAX_VAL 100

int main() {
    // Initialize random number generator
    srand(time(NULL));

    // Create a 2D array to represent the game table
    int table[ROWS][COLS];

    // Fill the table with random numbers
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            table[i][j] = rand() % MAX_VAL;
        }
    }

    // Print the table to the console
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%d ", table[i][j]);
        }
        printf("\n");
    }

    // Get the user's input for the starting row and column
    int startRow, startCol;
    printf("Enter the starting row (0-%d): ", ROWS - 1);
    scanf("%d", &startRow);
    printf("Enter the starting column (0-%d): ", COLS - 1);
    scanf("%d", &startCol);

    // Check if the starting position is valid
    if (startRow < 0 || startRow >= ROWS || startCol < 0 || startCol >= COLS) {
        printf("Invalid starting position. Please try again.\n");
        return 1;
    }

    // Create a stack to store the positions of the player
    int stack[ROWS * COLS];
    int top = -1;

    // Push the starting position onto the stack
    stack[++top] = startRow * COLS + startCol;

    // While the stack is not empty, pop the top position and check its neighbors
    while (top >= 0) {
        // Pop the top position from the stack
        int pos = stack[top--];
        int row = pos / COLS;
        int col = pos % COLS;

        // Check if the current position is the goal
        if (table[row][col] == MAX_VAL) {
            printf("Congratulations! You have reached the goal.\n");
            return 0;
        }

        // Check if the current position is a dead end
        int deadEnd = 1;
        if (row > 0 && table[row - 1][col] > table[row][col]) {
            deadEnd = 0;
            stack[++top] = (row - 1) * COLS + col;
        }
        if (row < ROWS - 1 && table[row + 1][col] > table[row][col]) {
            deadEnd = 0;
            stack[++top] = (row + 1) * COLS + col;
        }
        if (col > 0 && table[row][col - 1] > table[row][col]) {
            deadEnd = 0;
            stack[++top] = row * COLS + (col - 1);
        }
        if (col < COLS - 1 && table[row][col + 1] > table[row][col]) {
            deadEnd = 0;
            stack[++top] = row * COLS + (col + 1);
        }

        // If the current position is a dead end, remove it from the stack
        if (deadEnd) {
            table[row][col] = -1;
        }
    }

    // If the stack is empty, then there is no path to the goal
    printf("Sorry, there is no path to the goal.\n");

    return 0;
}