//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define WIDTH 800
#define HEIGHT 600

// Structure to represent a cell in the game of life
typedef struct {
    int x;
    int y;
    int alive;
} cell_t;

// Array to store all the cells in the game
cell_t cells[WIDTH * HEIGHT];

// Function to draw the game board
void draw_board() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (cells[y * WIDTH + x].alive) {
                printf(" %c", 'O'); // Draw an 'O' if the cell is alive
            } else {
                printf("   "); // Draw a space if the cell is dead
            }
        }
        printf("\n");
    }
}

// Function to update the game state
void update_game() {
    // Loop through all the cells in the game
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            // If the cell is alive and has two or three alive neighbors, leave it alive
            if (cells[y * WIDTH + x].alive && cells[y * WIDTH + x].alive == cells[y * WIDTH + x - 1].alive && cells[y * WIDTH + x].alive == cells[y * WIDTH + x + 1].alive) {
                cells[y * WIDTH + x].alive = 1; // Keep the cell alive
            } else {
                // If the cell is dead and has three alive neighbors, bring it to life
                if (!cells[y * WIDTH + x].alive && cells[y * WIDTH + x - 1].alive && cells[y * WIDTH + x + 1].alive) {
                    cells[y * WIDTH + x].alive = 1; // Bring the cell to life
                } else {
                    // If the cell is dead and has no alive neighbors, keep it dead
                    cells[y * WIDTH + x].alive = 0;
                }
            }
        }
    }
}

// Function to handle user input
void handle_input() {
    char command;
    int x, y;

    // Get the user's command from the keyboard
    scanf("%c", &command);

    // Check if the user pressed the 'c' key
    if (command == 'c') {
        // Get the cell's coordinates from the keyboard
        scanf("%d%d", &x, &y);

        // Set the cell's state to the opposite of its current state
        cells[y * WIDTH + x].alive = !cells[y * WIDTH + x].alive;
    }
}

int main() {
    // Initialize the game board and the cells
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            cells[y * WIDTH + x].alive = 0;
        }
    }

    // Set the background color
    printf(" \033[40m");

    // Set the game title
    printf("Game of Life\033[0m");

    // Draw the game board
    draw_board();

    // Update the game state
    update_game();

    // Handle user input
    handle_input();

    // Wait for the user to press a key
    getch();

    return 0;
}