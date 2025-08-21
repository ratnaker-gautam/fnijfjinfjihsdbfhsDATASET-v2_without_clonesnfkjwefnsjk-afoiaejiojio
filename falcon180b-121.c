//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Set the size of the game board
#define BOARD_SIZE 20

// Define the cell states
#define DEAD 0
#define ALIVE 1

// Set the initial state of the board
int board[BOARD_SIZE][BOARD_SIZE] = { {0} };

// Function to initialize the board with random cells
void initialize_board() {
    srand(time(NULL));
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board[i][j] = rand() % 2;
        }
    }
}

// Function to print the current state of the board
void print_board() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j] == DEAD) {
                printf("  ");
            } else {
                printf("* ");
            }
        }
        printf("\n");
    }
}

// Function to count the number of alive neighbors of a cell
int count_neighbors(int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if ((i!= 0 || j!= 0) && (x + i >= 0 && x + i < BOARD_SIZE) && (y + j >= 0 && y + j < BOARD_SIZE)) {
                count += board[x + i][y + j];
            }
        }
    }
    return count;
}

// Function to update the state of the board
void update_board() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            int neighbors = count_neighbors(i, j);
            if (board[i][j] == DEAD && neighbors == 3) {
                board[i][j] = ALIVE;
            } else if (board[i][j] == ALIVE && (neighbors < 2 || neighbors > 3)) {
                board[i][j] = DEAD;
            }
        }
    }
}

// Function to simulate one generation of the game
void simulate_generation() {
    print_board();
    update_board();
}

// Main function to run the game
int main() {
    initialize_board();
    for (int i = 0; i < 10; i++) {
        simulate_generation();
        printf("\nPress Enter to continue...\n");
        getchar();
    }
    return 0;
}