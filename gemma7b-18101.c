//Gemma-7B DATASET v1.0 Category: Game of Life ; Style: real-life
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 10
#define HEIGHT 10

void drawBoard(int **board)
{
    for(int r = 0; r < HEIGHT; r++)
    {
        for(int c = 0; c < WIDTH; c++)
        {
            printf("%c ", board[r][c] ? '*' : '.');
        }
        printf("\n");
    }
}

int main()
{
    int **board = (int**)malloc(HEIGHT * sizeof(int*));
    for(int r = 0; r < HEIGHT; r++)
    {
        board[r] = (int*)malloc(WIDTH * sizeof(int));
    }

    // Seed the random number generator
    srand(time(NULL));

    // Create the initial board
    for(int r = 0; r < HEIGHT; r++)
    {
        for(int c = 0; c < WIDTH; c++)
        {
            board[r][c] = rand() % 2;
        }
    }

    // Simulate the game of life
    int generation = 0;
    while(!board[0][0] || board[HEIGHT - 1][WIDTH - 1])
    {
        drawBoard(board);
        printf("Generation: %d\n", generation);

        // Calculate the next generation
        int **nextBoard = (int**)malloc(HEIGHT * sizeof(int*));
        for(int r = 0; r < HEIGHT; r++)
        {
            nextBoard[r] = (int*)malloc(WIDTH * sizeof(int));
        }

        for(int r = 0; r < HEIGHT; r++)
        {
            for(int c = 0; c < WIDTH; c++)
            {
                int neighbors = 0;
                for(int dr = -1; dr <= 1; dr++)
                {
                    for(int dc = -1; dc <= 1; dc++)
                    {
                        if(board[r + dr][c + dc] && board[r + dr][c + dc] != board[r][c])
                        {
                            neighbors++;
                        }
                    }
                }

                nextBoard[r][c] = (board[r][c] && neighbors >= 2) || neighbors == 3;
            }
        }

        // Free the previous generation
        for(int r = 0; r < HEIGHT; r++)
        {
            free(board[r]);
        }
        free(board);

        // Copy the next generation to the current generation
        board = nextBoard;
        generation++;
    }

    drawBoard(board);
    printf("Generation: %d\n", generation);

    // Free the board
    for(int r = 0; r < HEIGHT; r++)
    {
        free(board[r]);
    }
    free(board);

    return 0;
}