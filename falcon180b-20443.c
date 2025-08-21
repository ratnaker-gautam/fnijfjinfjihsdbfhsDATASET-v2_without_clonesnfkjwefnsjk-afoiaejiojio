//Falcon-180B DATASET v1.0 Category: Procedurally Generated Maze ; Style: futuristic
#include<stdio.h>
#include<stdlib.h>
#include<time.h>
#define ROW 10
#define COL 20

void generateMaze(int maze[ROW][COL]);
void printMaze(int maze[ROW][COL]);
void solveMaze(int maze[ROW][COL]);

int main()
{
    int maze[ROW][COL];
    srand(time(NULL));
    generateMaze(maze);
    printf("The maze has been generated.\n");
    printMaze(maze);
    printf("The maze has been printed.\n");
    solveMaze(maze);
    printf("The maze has been solved.\n");
    return 0;
}

void generateMaze(int maze[ROW][COL])
{
    int i, j;
    for(i=0;i<ROW;i++)
    {
        for(j=0;j<COL;j++)
        {
            maze[i][j] = rand()%2;
        }
    }
}

void printMaze(int maze[ROW][COL])
{
    int i, j;
    for(i=0;i<ROW;i++)
    {
        for(j=0;j<COL;j++)
        {
            if(maze[i][j] == 0)
            {
                printf("  ");
            }
            else
            {
                printf("██");
            }
        }
        printf("\n");
    }
}

void solveMaze(int maze[ROW][COL])
{
    int i, j, x, y;
    printf("Solving the maze...\n");
    for(i=0;i<ROW;i++)
    {
        for(j=0;j<COL;j++)
        {
            if(maze[i][j] == 0)
            {
                x = i;
                y = j;
                while(maze[x][y] == 0)
                {
                    maze[x][y] = 1;
                    x++;
                    y++;
                }
            }
        }
    }
    printf("The maze has been solved.\n");
}