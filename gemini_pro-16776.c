//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 512
#define HEIGHT 512

int main()
{
    // Initialize the board
    int board[WIDTH][HEIGHT];
    for (int i = 0; i < WIDTH; i++)
    {
        for (int j = 0; j < HEIGHT; j++)
        {
            board[i][j] = rand() % 2;
        }
    }

    // Main game loop
    while (1)
    {
        // Display the board
        printf("\n");
        for (int i = 0; i < WIDTH; i++)
        {
            for (int j = 0; j < HEIGHT; j++)
            {
                printf("%c", board[i][j] ? '#' : '.');
            }
            printf("\n");
        }

        // Update the board
        int newBoard[WIDTH][HEIGHT];
        for (int i = 0; i < WIDTH; i++)
        {
            for (int j = 0; j < HEIGHT; j++)
            {
                // Count the number of living neighbors
                int neighbors = 0;
                for (int di = -1; di <= 1; di++)
                {
                    for (int dj = -1; dj <= 1; dj++)
                    {
                        if (di == 0 && dj == 0)
                            continue;
                        int ni = i + di;
                        int nj = j + dj;
                        if (ni < 0 || ni >= WIDTH || nj < 0 || nj >= HEIGHT)
                            continue;
                        neighbors += board[ni][nj];
                    }
                }

                // Apply the rules of the game
                if (board[i][j])
                {
                    newBoard[i][j] = (neighbors == 2 || neighbors == 3);
                }
                else
                {
                    newBoard[i][j] = (neighbors == 3);
                }
            }
        }

        // Copy the new board to the old board
        for (int i = 0; i < WIDTH; i++)
        {
            for (int j = 0; j < HEIGHT; j++)
            {
                board[i][j] = newBoard[i][j];
            }
        }

        // Sleep for a bit
        usleep(100000);
    }

    return 0;
}