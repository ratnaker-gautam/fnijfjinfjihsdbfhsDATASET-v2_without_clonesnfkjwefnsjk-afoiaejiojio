//Gemma-7B DATASET v1.0 Category: Percolation Simulator ; Style: retro
#include <stdlib.h>
#include <stdio.h>

#define DIM 10

int main()
{
    int board[DIM][DIM] = {0};
    int x, y, water_pos[DIM][DIM] = {{0}};
    int num_waters = 0;

    // Initialize the board
    for(x = 0; x < DIM; x++)
    {
        for(y = 0; y < DIM; y++)
        {
            board[x][y] = 0;
        }
    }

    // Place the water
    water_pos[5][5] = 1;
    water_pos[4][5] = 1;
    water_pos[3][5] = 1;
    water_pos[2][5] = 1;
    water_pos[2][4] = 1;

    // Percolation
    for(x = 0; x < DIM; x++)
    {
        for(y = 0; y < DIM; y++)
        {
            if(water_pos[x][y] == 1)
            {
                board[x][y] = 1;

                // Check the four neighbors
                if(board[x-1][y] == 0 && water_pos[x-1][y] == 1)
                {
                    board[x-1][y] = 1;
                }
                if(board[x+1][y] == 0 && water_pos[x+1][y] == 1)
                {
                    board[x+1][y] = 1;
                }
                if(board[x][y-1] == 0 && water_pos[x][y-1] == 1)
                {
                    board[x][y-1] = 1;
                }
                if(board[x][y+1] == 0 && water_pos[x][y+1] == 1)
                {
                    board[x][y+1] = 1;
                }
            }
        }
    }

    // Print the result
    for(x = 0; x < DIM; x++)
    {
        for(y = 0; y < DIM; y++)
        {
            printf("%d ", board[x][y]);
        }
        printf("\n");
    }

    return 0;
}