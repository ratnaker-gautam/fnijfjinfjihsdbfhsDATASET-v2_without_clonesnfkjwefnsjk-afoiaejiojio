//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define WIDTH 80
#define HEIGHT 25
#define GENERATIONS 100

// Define the game board
char board[HEIGHT][WIDTH];

// Define the neighborhood around a cell
int neighbors[8][2] = {
    {-1, -1}, { 0, -1}, { 1, -1},
    {-1,  0},           { 1,  0},
    {-1,  1}, { 0,  1}, { 1,  1}
};

// Function to initialize the game board
void initialize_board() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            board[i][j] = (rand() % 2) ? 'X' : ' ';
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

// Function to count the number of living neighbors around a cell
int count_neighbors(int row, int col) {
    int count = 0;
    for (int i = 0; i < 8; i++) {
        int neighbor_row = row + neighbors[i][0];
        int neighbor_col = col + neighbors[i][1];
        if (neighbor_row >= 0 && neighbor_row < HEIGHT && neighbor_col >= 0 && neighbor_col < WIDTH) {
            if (board[neighbor_row][neighbor_col] == 'X') {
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
            int count = count_neighbors(i, j);
            if (board[i][j] == 'X') {
                if (count < 2 || count > 3) {
                    new_board[i][j] = ' ';
                } else {
                    new_board[i][j] = 'X';
                }
            } else {
                if (count == 3) {
                    new_board[i][j] = 'X';
                } else {
                    new_board[i][j] = ' ';
                }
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
    // Initialize the game board
    initialize_board();

    // Print the initial game board
    print_board();

    // Update the game board based on the rules of the Game of Life for a number of generations
    for (int i = 0; i < GENERATIONS; i++) {
        update_board();
        print_board();
    }

    return 0;
}