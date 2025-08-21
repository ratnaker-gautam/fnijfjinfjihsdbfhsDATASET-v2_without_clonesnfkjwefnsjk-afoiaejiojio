//Gemma-7B DATASET v1.0 Category: Game of Life ; Style: lively
#include <stdio.h>
#include <stdlib.h>

#define MAX_CELLS 20

void draw_board(int **board)
{
    for (int r = 0; r < MAX_CELLS; r++)
    {
        for (int c = 0; c < MAX_CELLS; c++)
        {
            printf("%c ", board[r][c] ? '#' : '.');
        }
        printf("\n");
    }
}

int main()
{
    int **board = (int **)malloc(MAX_CELLS * sizeof(int *));
    for (int r = 0; r < MAX_CELLS; r++)
    {
        board[r] = (int *)malloc(MAX_CELLS * sizeof(int));
    }

    // Initialize the board
    for (int r = 0; r < MAX_CELLS; r++)
    {
        for (int c = 0; c < MAX_CELLS; c++)
        {
            board[r][c] = 0;
        }
    }

    // Seed the random number generator
    srand(time(NULL));

    // Place a random number of cells on the board
    for (int i = 0; i < 10; i++)
    {
        board[rand() % MAX_CELLS][rand() % MAX_CELLS] = 1;
    }

    // Simulate the game of life
    for (int t = 0; t < 10; t++)
    {
        draw_board(board);
        printf("Generation %d:\n", t);

        // Calculate the next generation
        for (int r = 0; r < MAX_CELLS; r++)
        {
            for (int c = 0; c < MAX_CELLS; c++)
            {
                int num_neighbors = 0;
                for (int dr = -1; dr <= 1; dr++)
                {
                    for (int dc = -1; dc <= 1; dc++)
                    {
                        if (board[r + dr][c + dc] && board[r][c] == 0)
                        {
                            num_neighbors++;
                        }
                    }
                }

                if (board[r][c] && num_neighbors < 2)
                {
                    board[r][c] = 0;
                }
                else if (board[r][c] == 0 && num_neighbors == 3)
                {
                    board[r][c] = 1;
                }
            }
        }
    }

    draw_board(board);
    printf("Final Generation:\n");

    // Free the memory
    for (int r = 0; r < MAX_CELLS; r++)
    {
        free(board[r]);
    }
    free(board);

    return 0;
}