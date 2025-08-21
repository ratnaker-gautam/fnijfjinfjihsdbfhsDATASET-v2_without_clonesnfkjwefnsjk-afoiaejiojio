//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 50
#define NEIGHBORS 8

// Function to print the game board
void print_board(int board[ROWS][COLS]) {
    int i, j;
    for(i=0; i<ROWS; i++) {
        for(j=0; j<COLS; j++) {
            if(board[i][j] == 1)
                printf("#");
            else
                printf(" ");
        }
        printf("\n");
    }
}

// Function to initialize the game board
void initialize_board(int board[ROWS][COLS]) {
    int i, j;
    for(i=0; i<ROWS; i++) {
        for(j=0; j<COLS; j++) {
            board[i][j] = 0;
        }
    }
}

// Function to calculate the next generation of cells
void next_generation(int board[ROWS][COLS]) {
    int new_board[ROWS][COLS];
    int i, j, k, count;

    // Copy the current board to the new board
    for(i=0; i<ROWS; i++) {
        for(j=0; j<COLS; j++) {
            new_board[i][j] = board[i][j];
        }
    }

    // Calculate the next generation
    for(i=0; i<ROWS; i++) {
        for(j=0; j<COLS; j++) {
            count = 0;
            for(k=-1; k<=1; k++) {
                if(i+k >= 0 && i+k < ROWS) {
                    for(int l=-1; l<=1; l++) {
                        if(j+l >= 0 && j+l < COLS) {
                            if(new_board[i+k][j+l] == 1)
                                count++;
                        }
                    }
                }
            }
            if(board[i][j] == 1 && (count < 2 || count > 3))
                new_board[i][j] = 0;
            else if(board[i][j] == 0 && count == 3)
                new_board[i][j] = 1;
        }
    }

    // Copy the new board to the current board
    for(i=0; i<ROWS; i++) {
        for(j=0; j<COLS; j++) {
            board[i][j] = new_board[i][j];
        }
    }
}

// Main function
int main() {
    int board[ROWS][COLS];
    int i, j;

    // Seed the random number generator
    srand(time(NULL));

    // Initialize the game board
    initialize_board(board);

    // Print the initial game board
    printf("Initial board:\n");
    print_board(board);

    // Run the game for 5 generations
    for(i=0; i<5; i++) {
        printf("\nGeneration %d:\n", i+1);
        print_board(board);
        next_generation(board);
    }

    return 0;
}