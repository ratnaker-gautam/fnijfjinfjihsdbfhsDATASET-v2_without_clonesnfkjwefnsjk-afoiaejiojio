//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: scalable
#include<stdio.h>
#include<stdlib.h>
#include<time.h>

#define ROWS 20 //number of rows
#define COLS 30 //number of columns
#define DROPS 500 //number of drops
#define THRESHOLD 3 //threshold value for percolation

//function to initialize the grid with boundaries
void init_grid(int grid[ROWS][COLS])
{
    int i,j;
    for(i=0;i<ROWS;i++)
    {
        for(j=0;j<COLS;j++)
        {
            if(i==0 || j==0 || i==ROWS-1 || j==COLS-1)
                grid[i][j] = 1; //boundary
            else
                grid[i][j] = 0; //initially empty
        }
    }
}

//function to check if a site is open or not
int is_open(int grid[ROWS][COLS], int x, int y)
{
    if(x<0 || y<0 || x>=ROWS || y>=COLS)
        return 0;
    else if(grid[x][y]==0)
        return 1; //site is open
    else
        return 0; //site is occupied
}

//function to check if there is percolation or not
int is_percolated(int grid[ROWS][COLS])
{
    int i,j;
    for(i=1;i<ROWS-1;i++)
    {
        for(j=1;j<COLS-1;j++)
        {
            if(grid[i][j]==0) //check if site is open
                return 0; //no percolation
        }
    }
    return 1; //percolation
}

//function to simulate the percolation process
void simulate_percolation(int grid[ROWS][COLS])
{
    int i,j,k,x,y,count=0;
    for(k=0;k<DROPS;k++)
    {
        i = rand()%ROWS; //random row
        j = rand()%COLS; //random column
        if(is_open(grid,i,j)) //if site is open
        {
            grid[i][j] = 1; //occupy the site
            count++; //increment the count of occupied sites
            if(count==THRESHOLD) //check for percolation
            {
                printf("Percolation occurs at drop %d\n",k+1);
                break;
            }
        }
    }
}

int main()
{
    int grid[ROWS][COLS];
    srand(time(NULL)); //initialize random seed
    init_grid(grid); //initialize the grid with boundaries
    simulate_percolation(grid); //simulate the percolation process
    return 0;
}