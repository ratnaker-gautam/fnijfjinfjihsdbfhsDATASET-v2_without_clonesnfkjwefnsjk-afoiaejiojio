//Gemma-7B DATASET v1.0 Category: Game of Life ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>

int main()
{
    // Define a 2D array to store the game board
    int board[5][5] = {{0, 0, 1, 0, 0},
                              {0, 1, 1, 1, 0},
                              {0, 0, 1, 0, 0},
                              {0, 1, 0, 1, 0},
                              {0, 0, 0, 0, 0}};

    // Initialize the game rules
    int rules[] = {3, 2, 2, 3};

    // Play the game
    game_of_life(board, rules);

    // Print the game board
    for (int r = 0; r < 5; r++)
    {
        for (int c = 0; c < 5; c++)
        {
            printf("%d ", board[r][c]);
        }
        printf("\n");
    }

    return 0;
}

void game_of_life(int **board, int *rules)
{
    // Calculate the number of neighbors for each cell
    for (int r = 0; r < 5; r++)
    {
        for (int c = 0; c < 5; c++)
        {
            int neighbors = 0;
            // Check the cells to the left
            if (c - 1 >= 0)
            {
                neighbors++;
            }
            // Check the cells above
            if (r - 1 >= 0)
            {
                neighbors++;
            }
            // Check the cells to the right
            if (c + 1 < 5)
            {
                neighbors++;
            }
            // Check the cells below
            if (r + 1 < 5)
            {
                neighbors++;
            }
            // Apply the game rules
            if (board[r][c] == 1 && neighbors < rules[0])
            {
                board[r][c] = 0;
            }
            else if (board[r][c] == 0 && neighbors == rules[1])
            {
                board[r][c] = 1;
            }
        }
    }
}