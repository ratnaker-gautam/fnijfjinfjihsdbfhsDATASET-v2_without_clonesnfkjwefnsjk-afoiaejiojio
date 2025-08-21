//Gemma-7B DATASET v1.0 Category: Game of Life ; Style: retro
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 20

int main()
{
    int board[MAX_SIZE][MAX_SIZE] = {{0}};
    int x, y;

    // Initialize the board
    for (x = 0; x < MAX_SIZE; x++)
    {
        for (y = 0; y < MAX_SIZE; y++)
        {
            board[x][y] = rand() % 2;
        }
    }

    // Print the board
    for (x = 0; x < MAX_SIZE; x++)
    {
        for (y = 0; y < MAX_SIZE; y++)
        {
            printf("%d ", board[x][y]);
        }
        printf("\n");
    }

    // Calculate the next generation
    for (x = 0; x < MAX_SIZE; x++)
    {
        for (y = 0; y < MAX_SIZE; y++)
        {
            int neighbors = 0;
            for (int dx = -1; dx <= 1; dx++)
            {
                for (int dy = -1; dy <= 1; dy++)
                {
                    if (board[x + dx][y + dy] == 1)
                    {
                        neighbors++;
                    }
                }
            }

            if (board[x][y] == 1 && neighbors < 2)
            {
                board[x][y] = 0;
            }
            else if (board[x][y] == 0 && neighbors == 3)
            {
                board[x][y] = 1;
            }
        }
    }

    // Print the next generation
    for (x = 0; x < MAX_SIZE; x++)
    {
        for (y = 0; y < MAX_SIZE; y++)
        {
            printf("%d ", board[x][y]);
        }
        printf("\n");
    }

    return 0;
}