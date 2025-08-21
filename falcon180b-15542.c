//Falcon-180B DATASET v1.0 Category: Procedurally Generated Maze ; Style: Cryptic
#include<stdio.h>
#include<stdlib.h>
#include<time.h>
#define N 10
#define M 10
int maze[N][M];
void create_maze(int maze[N][M])
{
    int i,j;
    for(i=0;i<N;i++)
    {
        for(j=0;j<M;j++)
        {
            maze[i][j]=0;
        }
    }
    int x=0,y=0;
    maze[x][y]=1;
    srand(time(NULL));
    int dir[4][2]={{0,1},{0,-1},{1,0},{-1,0}};
    while(1)
    {
        int r=rand()%4;
        int nx=x+dir[r][0];
        int ny=y+dir[r][1];
        if(nx>=0 && nx<N && ny>=0 && ny<M && maze[nx][ny]==0)
        {
            maze[nx][ny]=1;
            x=nx;
            y=ny;
        }
        else
        {
            break;
        }
    }
}
void print_maze(int maze[N][M])
{
    int i,j;
    for(i=0;i<N;i++)
    {
        for(j=0;j<M;j++)
        {
            if(maze[i][j]==0)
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
int main()
{
    int maze[N][M];
    create_maze(maze);
    print_maze(maze);
    return 0;
}