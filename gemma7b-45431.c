//Gemma-7B DATASET v1.0 Category: Game of Life ; Style: shape shifting
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 20

int main()
{
    // Game board
    int board[WIDTH][HEIGHT] = {{0, 0, 1, 1, 0, 0, 0, 0, 0, 0,
                              0, 1, 1, 0, 0, 0, 0, 0, 0, 0,
                              0, 0, 1, 1, 0, 0, 0, 0, 0, 0,
                              0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
                              0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
                              1, 0, 0, 0, 0, 0, 0, 0, 0, 0,
                              0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
                              0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
                              0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
                              0, 0, 0, 0, 0, 0, 0, 0, 0, 0}};

    // Seed the random number generator
    srand(time(NULL));

    // Simulate the game of life
    for (int i = 0; i < 10; i++)
    {
        // Calculate the number of neighbors for each cell
        for (int x = 0; x < WIDTH; x++)
        {
            for (int y = 0; y < HEIGHT; y++)
            {
                int neighbors = 0;
                if (x > 0) neighbors++;
                if (x < WIDTH - 1) neighbors++;
                if (y > 0) neighbors++;
                if (y < HEIGHT - 1) neighbors++;

                // Apply the game of life rules
                if (board[x][y] == 1 && neighbors < 2) board[x][y] = 0;
                if (board[x][y] == 0 && neighbors == 3) board[x][y] = 1;
            }
        }

        // Print the game board
        for (int x = 0; x < WIDTH; x++)
        {
            for (int y = 0; y < HEIGHT; y++)
            {
                printf("%d ", board[x][y]);
            }
            printf("\n");
        }

        // Pause the game
        sleep(1);
    }

    return 0;
}