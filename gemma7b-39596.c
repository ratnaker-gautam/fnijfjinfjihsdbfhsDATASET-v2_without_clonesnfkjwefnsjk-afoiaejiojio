//Gemma-7B DATASET v1.0 Category: Game of Life ; Style: random
#include <stdio.h>
#include <stdlib.h>

#define MAX 10

void draw_board(int **board)
{
    for (int r = 0; r < MAX; r++)
    {
        for (int c = 0; c < MAX; c++)
        {
            printf("%c ", board[r][c] == 0 ? '.' : board[r][c] == 1 ? 'X' : 'O');
        }
        printf("\n");
    }
}

int main()
{
    int **board = (int **)malloc(MAX * sizeof(int *));
    for (int r = 0; r < MAX; r++)
    {
        board[r] = (int *)malloc(MAX * sizeof(int));
    }

    int game_of_life(int **board)
    {
        for (int r = 0; r < MAX; r++)
        {
            for (int c = 0; c < MAX; c++)
            {
                int neighbours = 0;
                if (r - 1 >= 0) neighbours++;
                if (r + 1 < MAX) neighbours++;
                if (c - 1 >= 0) neighbours++;
                if (c + 1 < MAX) neighbours++;

                if (board[r][c] == 1 && neighbours < 2) board[r][c] = 0;
                if (board[r][c] == 0 && neighbours == 3) board[r][c] = 1;
            }
        }
    }

    // Randomly initialize the board
    for (int r = 0; r < MAX; r++)
    {
        for (int c = 0; c < MAX; c++)
        {
            board[r][c] = rand() % 2;
        }
    }

    // Draw the initial board
    draw_board(board);

    // Simulate the game of life for 10 generations
    for (int gen = 0; gen < 10; gen++)
    {
        game_of_life(board);
        draw_board(board);
    }

    // Free the memory allocated for the board
    for (int r = 0; r < MAX; r++)
    {
        free(board[r]);
    }
    free(board);

    return 0;
}