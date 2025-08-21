//Gemma-7B DATASET v1.0 Category: Game of Life ; Style: grateful
#include <stdio.h>
#include <stdlib.h>

int main()
{
    int i, j, k, l, board[10][10], alive[10][10], seed[10][10];
    for(i=0; i<10; i++)
    {
        for(j=0; j<10; j++)
        {
            board[i][j] = 0;
            alive[i][j] = 0;
            seed[i][j] = 0;
        }
    }

    // Seed the board
    seed[5][5] = 1;
    seed[5][6] = 1;
    seed[6][5] = 1;
    seed[6][6] = 1;

    // Calculate the number of alive cells for each cell
    for(k=0; k<10; k++)
    {
        for(l=0; l<10; l++)
        {
            alive[k][l] = 0;
            for(i=0; i<10; i++)
            {
                for(j=0; j<10; j++)
                {
                    if(board[i][j] == 1 && (i==k || j==l))
                    {
                        alive[k][l]++;
                    }
                }
            }
        }
    }

    // Update the board with the number of alive cells
    for(i=0; i<10; i++)
    {
        for(j=0; j<10; j++)
        {
            if(alive[i][j] < 2)
            {
                board[i][j] = 0;
            }
            else if(alive[i][j] == 2)
            {
                board[i][j] = 1;
            }
        }
    }

    // Print the final board
    for(i=0; i<10; i++)
    {
        for(j=0; j<10; j++)
        {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }

    return 0;
}