//Falcon-180B DATASET v1.0 Category: Procedurally Generated Maze ; Style: introspective
#include<stdio.h>
#include<stdlib.h>
#include<time.h>
#define WIDTH 20
#define HEIGHT 10

void generateMaze(char maze[HEIGHT][WIDTH]);
void printMaze(char maze[HEIGHT][WIDTH]);
int main()
{
    srand(time(NULL));
    char maze[HEIGHT][WIDTH];
    generateMaze(maze);
    printMaze(maze);
    return 0;
}

void generateMaze(char maze[HEIGHT][WIDTH])
{
    int x,y;
    for(y=0;y<HEIGHT;y++)
    {
        for(x=0;x<WIDTH;x++)
        {
            maze[y][x] = rand()%2;
        }
    }
    int startX = rand()%WIDTH;
    int startY = rand()%HEIGHT;
    maze[startY][startX] = 0;
    int endX = rand()%WIDTH;
    int endY = rand()%HEIGHT;
    maze[endY][endX] = 2;
    int count = 0;
    while(count<100)
    {
        int dx[] = {0,1,0,-1};
        int dy[] = {1,0,-1,0};
        int nx,ny;
        int i;
        for(i=0;i<4;i++)
        {
            nx = startX + dx[i];
            ny = startY + dy[i];
            if(nx>=0 && nx<WIDTH && ny>=0 && ny<HEIGHT && maze[ny][nx] == 1)
            {
                maze[ny][nx] = 0;
                count++;
            }
        }
        startX = endX;
        startY = endY;
        endX = rand()%WIDTH;
        endY = rand()%HEIGHT;
        maze[endY][endX] = 2;
    }
}

void printMaze(char maze[HEIGHT][WIDTH])
{
    int x,y;
    for(y=0;y<HEIGHT;y++)
    {
        for(x=0;x<WIDTH;x++)
        {
            if(maze[y][x] == 1)
            {
                printf("X ");
            }
            else if(maze[y][x] == 0)
            {
                printf("  ");
            }
            else if(maze[y][x] == 2)
            {
                printf("E ");
            }
            else
            {
                printf("? ");
            }
        }
        printf("\n");
    }
}