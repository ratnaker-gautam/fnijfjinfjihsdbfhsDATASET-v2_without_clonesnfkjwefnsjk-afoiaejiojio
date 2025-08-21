//Gemma-7B DATASET v1.0 Category: Game of Life ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 20

int main()
{
    // Create a game board
    int board[WIDTH][HEIGHT] = {{0}};

    // Seed the random number generator
    srand(time(NULL));

    // Initialize the game board with random cells
    for (int x = 0; x < WIDTH; x++)
    {
        for (int y = 0; y < HEIGHT; y++)
        {
            board[x][y] = rand() % 2;
        }
    }

    // Play the game
    while (1)
    {
        // Print the game board
        for (int x = 0; x < WIDTH; x++)
        {
            for (int y = 0; y < HEIGHT; y++)
            {
                printf("%d ", board[x][y]);
            }
            printf("\n");
        }

        // Calculate the next generation of cells
        for (int x = 0; x < WIDTH; x++)
        {
            for (int y = 0; y < HEIGHT; y++)
            {
                int numNeighbors = 0;
                for (int dx = -1; dx <= 1; dx++)
                {
                    for (int dy = -1; dy <= 1; dy++)
                    {
                        if (x + dx >= 0 && x + dx < WIDTH && y + dy >= 0 && y + dy < HEIGHT && board[x + dx][y + dy] == 1)
                        {
                            numNeighbors++;
                        }
                    }
                }

                if (board[x][y] == 1 && numNeighbors < 2)
                {
                    board[x][y] = 0;
                }
                else if (board[x][y] == 0 && numNeighbors == 3)
                {
                    board[x][y] = 1;
                }
            }
        }

        // Check if the game is over
        if (board[0][0] == 0 && board[WIDTH - 1][HEIGHT - 1] == 0)
        {
            break;
        }

        // Sleep for a while
        sleep(1);
    }

    // Print the final game board
    for (int x = 0; x < WIDTH; x++)
    {
        for (int y = 0; y < HEIGHT; y++)
        {
            printf("%d ", board[x][y]);
        }
        printf("\n");
    }

    return 0;
}