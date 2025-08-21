//Gemma-7B DATASET v1.0 Category: Game of Life ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CELLS 20

void draw_board(int **board)
{
    for(int r = 0; r < MAX_CELLS; r++)
    {
        for(int c = 0; c < MAX_CELLS; c++)
        {
            printf("%c ", board[r][c] ? '#' : '.');
        }
        printf("\n");
    }
}

int main()
{
    int **board = (int**)malloc(MAX_CELLS * sizeof(int*));
    for(int r = 0; r < MAX_CELLS; r++)
    {
        board[r] = (int*)malloc(MAX_CELLS * sizeof(int));
    }

    // Seed the random number generator
    srand(time(NULL));

    // Randomly set some cells to alive
    for(int r = 0; r < MAX_CELLS; r++)
    {
        for(int c = 0; c < MAX_CELLS; c++)
        {
            board[r][c] = rand() % 2;
        }
    }

    // Draw the initial board
    draw_board(board);

    // Simulate Game of Life
    for(int t = 0; t < 10; t++)
    {
        // Calculate the number of neighbors for each cell
        for(int r = 0; r < MAX_CELLS; r++)
        {
            for(int c = 0; c < MAX_CELLS; c++)
            {
                int num_neighbors = 0;
                for(int dr = -1; dr <= 1; dr++)
                {
                    for(int dc = -1; dc <= 1; dc++)
                    {
                        if(board[r + dr][c + dc] && board[r + dr][c + dc] != board[r][c])
                        {
                            num_neighbors++;
                        }
                    }
                }

                // Apply the Game of Life rules
                if(board[r][c] && (num_neighbors < 2 || num_neighbors > 3))
                {
                    board[r][c] = 0;
                }
                else if(!board[r][c] && num_neighbors == 3)
                {
                    board[r][c] = 1;
                }
            }
        }

        // Draw the board after each iteration
        draw_board(board);
    }

    // Free the memory allocated for the board
    for(int r = 0; r < MAX_CELLS; r++)
    {
        free(board[r]);
    }
    free(board);

    return 0;
}