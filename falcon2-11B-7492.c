//Falcon2-11B DATASET v1.0 Category: Percolation Simulator ; Style: calm
#include<stdio.h>
#include<stdlib.h>
#include<time.h>

#define ROWS 50
#define COLS 50

int main()
{
    int i, j, k, l, m;
    int board[ROWS][COLS];

    //initialize board with 0
    for(i=0;i<ROWS;i++)
    {
        for(j=0;j<COLS;j++)
        {
            board[i][j]=0;
        }
    }

    srand(time(NULL));

    //fill board with 1's at random
    for(i=0;i<ROWS;i++)
    {
        for(j=0;j<COLS;j++)
        {
            l=(rand()%2);
            if(l==1)
            {
                board[i][j]=1;
            }
        }
    }

    int occupied[ROWS][COLS];

    //fill occupied with 1's at random
    for(i=0;i<ROWS;i++)
    {
        for(j=0;j<COLS;j++)
        {
            l=(rand()%2);
            if(l==1)
            {
                occupied[i][j]=1;
            }
        }
    }

    //initialize neighbor list
    int neighbors[4][2];

    //initialize number of neighboring 1's to 0
    int num_neighbors[ROWS][COLS];

    for(i=0;i<ROWS;i++)
    {
        for(j=0;j<COLS;j++)
        {
            neighbors[0][0]=i;
            neighbors[0][1]=j;
            neighbors[1][0]=i;
            neighbors[1][1]=j+1;
            neighbors[2][0]=i;
            neighbors[2][1]=j-1;
            neighbors[3][0]=i+1;
            neighbors[3][1]=j;

            num_neighbors[i][j]=0;
        }
    }

    //check for neighboring 1's
    for(i=0;i<ROWS;i++)
    {
        for(j=0;j<COLS;j++)
        {
            if(board[i][j]==1)
            {
                k=0;
                l=0;
                m=0;

                for(k=0;k<4;k++)
                {
                    for(l=0;l<2;l++)
                    {
                        if(occupied[neighbors[k][l]]==1)
                        {
                            num_neighbors[i][j]++;
                        }
                    }
                }
            }
        }
    }

    int count=0;

    for(i=0;i<ROWS;i++)
    {
        for(j=0;j<COLS;j++)
        {
            if(board[i][j]==1)
            {
                if(num_neighbors[i][j]==0)
                {
                    count++;
                    board[i][j]=0;
                }
            }
        }
    }

    printf("The number of occupied squares in the percolation simulation is %d.\n",count);

    return 0;
}