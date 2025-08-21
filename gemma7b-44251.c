//Gemma-7B DATASET v1.0 Category: Game of Life ; Style: standalone
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 20

int main()
{
    int board[BOARD_SIZE][BOARD_SIZE] = {{0}};
    int x, y, i, j, generation = 0;

    // Seed random number generator
    srand(time(NULL));

    // Create a random board
    for (i = 0; i < BOARD_SIZE; i++)
    {
        for (j = 0; j < BOARD_SIZE; j++)
        {
            board[i][j] = rand() % 2;
        }
    }

    // Play the game for 10 generations
    for (generation = 0; generation < 10; generation++)
    {
        // Calculate the next generation
        for (i = 0; i < BOARD_SIZE; i++)
        {
            for (j = 0; j < BOARD_SIZE; j++)
            {
                int neighbors = 0;

                // Count the number of neighbors
                for (x = -1; x <= 1; x++)
                {
                    for (y = -1; y <= 1; y++)
                    {
                        if (x == 0 && y == 0)
                            continue;

                        if (board[i + x][j + y] == 1)
                            neighbors++;
                    }
                }

                // Apply the Game of Life rules
                if (board[i][j] == 1 && neighbors < 2)
                    board[i][j] = 0;
                else if (board[i][j] == 0 && neighbors == 3)
                    board[i][j] = 1;
            }
        }

        // Print the board
        for (i = 0; i < BOARD_SIZE; i++)
        {
            for (j = 0; j < BOARD_SIZE; j++)
            {
                printf("%d ", board[i][j]);
            }
            printf("\n");
        }

        // Pause the game
        system("pause");
    }

    return 0;
}