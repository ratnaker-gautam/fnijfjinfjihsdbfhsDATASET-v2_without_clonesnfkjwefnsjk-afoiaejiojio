//Gemma-7B DATASET v1.0 Category: Percolation Simulator ; Style: peaceful
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 25

int main()
{
    int board[BOARD_SIZE][BOARD_SIZE] = {{0}};
    int x, y, seed, rand_num;

    // Seed the random number generator
    srand(time(NULL));

    // Create the percolating system
    for (x = 0; x < BOARD_SIZE; x++)
    {
        for (y = 0; y < BOARD_SIZE; y++)
        {
            seed = rand() % 2;
            board[x][y] = seed;
        }
    }

    // Simulate the percolating water
    for (x = 0; x < BOARD_SIZE; x++)
    {
        for (y = 0; y < BOARD_SIZE; y++)
        {
            if (board[x][y] == 1)
            {
                // Spread the water to the neighboring cells
                rand_num = rand() % 4;
                switch (rand_num)
                {
                    case 0:
                        if (board[x - 1][y] == 0)
                            board[x - 1][y] = 1;
                        break;
                    case 1:
                        if (board[x + 1][y] == 0)
                            board[x + 1][y] = 1;
                        break;
                    case 2:
                        if (board[x][y - 1] == 0)
                            board[x][y - 1] = 1;
                        break;
                    case 3:
                        if (board[x][y + 1] == 0)
                            board[x][y + 1] = 1;
                        break;
                }
            }
        }
    }

    // Display the percolating system
    for (x = 0; x < BOARD_SIZE; x++)
    {
        for (y = 0; y < BOARD_SIZE; y++)
        {
            printf("%d ", board[x][y]);
        }
        printf("\n");
    }

    return 0;
}