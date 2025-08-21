//Gemma-7B DATASET v1.0 Category: Percolation Simulator ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIM 1000

int main()
{
    time_t t;
    srand(time(NULL));

    for (int sim = 0; sim < MAX_SIM; sim++)
    {
        int board[20][20] = {{0}};
        int x, y;

        // Percolation setup
        for (x = 0; x < 20; x++)
        {
            for (y = 0; y < 20; y++)
            {
                board[x][y] = rand() % 2;
            }
        }

        // Percolation iteration
        for (x = 0; x < 20; x++)
        {
            for (y = 0; y < 20; y++)
            {
                if (board[x][y] == 1 && (board[x-1][y] || board[x+1][y] || board[x][y-1] || board[x][y+1] == 1))
                {
                    board[x][y] = 2;
                }
            }
        }

        // Results
        for (x = 0; x < 20; x++)
        {
            for (y = 0; y < 20; y++)
            {
                printf("%d ", board[x][y]);
            }
            printf("\n");
        }

        printf("---------------------------------------\n");
    }

    return 0;
}