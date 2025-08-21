//LLAMA2-13B DATASET v1.0 Category: Table Game ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIN_WIDTH 800
#define WIN_HEIGHT 600

// Structure to represent a cell in the grid
typedef struct {
    int x;
    int y;
    int value;
} Cell;

// Function to generate a random number between 1 and 6
int random_number(void) {
    return (rand() % 6) + 1;
}

// Function to draw the grid
void draw_grid(Cell grid[WIN_WIDTH][WIN_HEIGHT]) {
    for (int i = 0; i < WIN_WIDTH; i++) {
        for (int j = 0; j < WIN_HEIGHT; j++) {
            printf("| %d |", grid[i][j].value);
        }
        printf("\n");
    }
}

// Function to update the grid based on the user input
void update_grid(Cell grid[WIN_WIDTH][WIN_HEIGHT], int user_input) {
    for (int i = 0; i < WIN_WIDTH; i++) {
        for (int j = 0; j < WIN_HEIGHT; j++) {
            if (user_input == grid[i][j].value) {
                // If the user input matches the value in the cell, do nothing
                continue;
            }
            // If the user input does not match the value in the cell, update the value
            grid[i][j].value = user_input;
        }
    }
}

int main(void) {
    // Initialize the grid with random values
    Cell grid[WIN_WIDTH][WIN_HEIGHT] = {
        {random_number(), random_number(), random_number()},
        {random_number(), random_number(), random_number()},
        {random_number(), random_number(), random_number()}
    };

    // Draw the grid
    draw_grid(grid);

    // Loop until the user quits
    while (1) {
        // Get the user input
        int user_input = getchar();

        // Update the grid based on the user input
        update_grid(grid, user_input);

        // Draw the grid again
        draw_grid(grid);

        // Check if the user has quit
        if (user_input == EOF) {
            break;
        }
    }

    return 0;
}