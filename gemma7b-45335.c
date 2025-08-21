//Gemma-7B DATASET v1.0 Category: Game of Life ; Style: detailed
#include <stdlib.h>
#include <stdio.h>

#define MAX_SIZE 10

int main()
{
    int **board = NULL;
    int **next_board = NULL;
    int size = MAX_SIZE;

    // Allocate memory for the game board and next board
    board = malloc(size * size * sizeof(int));
    next_board = malloc(size * size * sizeof(int));

    // Initialize the game board
    for (int i = 0; i < size; i++)
    {
        for (int j = 0; j < size; j++)
        {
            board[i][j] = 0;
        }
    }

    // Simulate a game of life
    for (int t = 0; t < 10; t++)
    {
        // Calculate the next generation of the game board
        calculate_next_generation(board, next_board, size);

        // Copy the next generation of the game board to the current generation
        for (int i = 0; i < size; i++)
        {
            for (int j = 0; j < size; j++)
            {
                board[i][j] = next_board[i][j];
            }
        }

        // Print the game board
        for (int i = 0; i < size; i++)
        {
            for (int j = 0; j < size; j++)
            {
                printf("%d ", board[i][j]);
            }
            printf("\n");
        }

        // Free the memory allocated for the next generation of the game board
        free(next_board);
    }

    // Free the memory allocated for the game board
    free(board);

    return 0;
}

void calculate_next_generation(int **board, int **next_board, int size)
{
    for (int i = 0; i < size; i++)
    {
        for (int j = 0; j < size; j++)
        {
            int num_neighbors = 0;

            // Count the number of neighbors for each cell
            for (int r = -1; r <= 1; r++)
            {
                for (int c = -1; c <= 1; c++)
                {
                    if (r == 0 && c == 0)
                    {
                        continue;
                    }

                    if (board[i + r][j + c] == 1)
                    {
                        num_neighbors++;
                    }
                }
            }

            // Set the next generation of the cell
            next_board[i][j] = (num_neighbors == 2 || num_neighbors == 3) ? 1 : 0;
        }
    }
}