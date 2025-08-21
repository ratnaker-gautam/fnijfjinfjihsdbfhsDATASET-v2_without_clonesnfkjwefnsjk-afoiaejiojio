//Gemma-7B DATASET v1.0 Category: Game of Life ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>

// Define the number of squares in the grid
#define NUM_SQUARES 10

// Define the maximum number of generations
#define MAX_GENERATIONS 10

// Define the game board
int board[NUM_SQUARES][NUM_SQUARES];

// Define the rules of the game
void play_game()
{
    // Calculate the number of living cells in each square
    for (int r = 0; r < NUM_SQUARES; r++)
    {
        for (int c = 0; c < NUM_SQUARES; c++)
        {
            int num_living_cells = 0;
            // Check the four neighboring squares
            if (board[r - 1][c] == 1) num_living_cells++;
            if (board[r + 1][c] == 1) num_living_cells++;
            if (board[r][c - 1] == 1) num_living_cells++;
            if (board[r][c + 1] == 1) num_living_cells++;

            // Apply the rules of survival and reproduction
            if (board[r][c] == 0 && num_living_cells == 3) board[r][c] = 1;
            if (board[r][c] == 1 && (num_living_cells < 2 || num_living_cells > 3)) board[r][c] = 0;
        }
    }
}

// Main game loop
int main()
{
    // Initialize the game board
    for (int r = 0; r < NUM_SQUARES; r++)
    {
        for (int c = 0; c < NUM_SQUARES; c++)
        {
            board[r][c] = 0;
        }
    }

    // Set the initial conditions
    board[5][5] = 1;
    board[5][6] = 1;
    board[6][5] = 1;
    board[6][6] = 1;

    // Play the game for a number of generations
    for (int generation = 0; generation < MAX_GENERATIONS; generation++)
    {
        play_game();
    }

    // Print the final game board
    for (int r = 0; r < NUM_SQUARES; r++)
    {
        for (int c = 0; c < NUM_SQUARES; c++)
        {
            printf("%d ", board[r][c]);
        }
        printf("\n");
    }

    return 0;
}