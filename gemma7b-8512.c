//Gemma-7B DATASET v1.0 Category: Game of Life ; Style: brave
#include <stdio.h>
#include <stdlib.h>

int main()
{
    system("clear");
    char board[20][20] = {{0}};
    int generation = 0;

    // Initialize the board
    for (int r = 0; r < 20; r++)
    {
        for (int c = 0; c < 20; c++)
        {
            board[r][c] = rand() % 2;
        }
    }

    // Game loop
    while (1)
    {
        system("clear");

        // Print the board
        for (int r = 0; r < 20; r++)
        {
            for (int c = 0; c < 20; c++)
            {
                printf("%c ", board[r][c] ? '#' : '.');
            }
            printf("\n");
        }

        // Calculate the next generation
        for (int r = 0; r < 20; r++)
        {
            for (int c = 0; c < 20; c++)
            {
                int neighbors = 0;
                for (int dr = -1; dr <= 1; dr++)
                {
                    for (int dc = -1; dc <= 1; dc++)
                    {
                        if (board[r + dr][c + dc] == 1)
                        {
                            neighbors++;
                        }
                    }
                }

                if (board[r][c] == 1 && neighbors < 2)
                {
                    board[r][c] = 0;
                }
                else if (board[r][c] == 0 && neighbors == 3)
                {
                    board[r][c] = 1;
                }
            }
        }

        // Increment the generation
        generation++;

        // Check if the game is over
        if (generation > 10)
        {
            break;
        }
    }

    // Print the final board
    system("clear");

    for (int r = 0; r < 20; r++)
    {
        for (int c = 0; c < 20; c++)
        {
            printf("%c ", board[r][c] ? '#' : '.');
        }
        printf("\n");
    }

    return 0;
}