//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25
#define ALIVE 'X'
#define DEAD '.'

// Global array to store the game board
char board[HEIGHT][WIDTH];

// Function to initialize the game board with random values
void init_board() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            board[i][j] = (rand() % 2 == 0) ? ALIVE : DEAD;
        }
    }
}

// Function to print the game board
void print_board() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", board[i][j]);
        }
        printf("\n");
    }
}

// Function to count the number of alive neighbors of a cell
int count_neighbors(int x, int y) {
    int count = 0;
    for (int i = x - 1; i <= x + 1; i++) {
        for (int j = y - 1; j <= y + 1; j++) {
            if (i >= 0 && i < HEIGHT && j >= 0 && j < WIDTH && !(i == x && j == y) && board[i][j] == ALIVE) {
                count++;
            }
        }
    }
    return count;
}

// Function to update the game board based on the rules of the Game of Life
void update_board() {
    char new_board[HEIGHT][WIDTH];
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int neighbors = count_neighbors(i, j);
            if (board[i][j] == ALIVE) {
                new_board[i][j] = (neighbors == 2 || neighbors == 3) ? ALIVE : DEAD;
            } else {
                new_board[i][j] = (neighbors == 3) ? ALIVE : DEAD;
            }
        }
    }
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            board[i][j] = new_board[i][j];
        }
    }
}

int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Initialize the game board
    init_board();

    // Print the initial game board
    printf("Initial board:\n");
    print_board();

    // Run the Game of Life for 10 generations
    for (int i = 0; i < 10; i++) {
        // Update the game board
        update_board();

        // Print the updated game board
        printf("\nGeneration %d:\n", i + 1);
        print_board();
    }

    return 0;
}