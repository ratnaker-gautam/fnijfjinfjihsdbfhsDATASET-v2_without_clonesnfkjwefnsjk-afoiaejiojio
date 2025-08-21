//Falcon-180B DATASET v1.0 Category: Procedurally Generated Maze ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int maze[20][20]; // maze to be generated
int visited[20][20]; // visited cells

// function to generate maze
void generateMaze(int x, int y)
{
    int dir[4][2] = {{0,-1}, {0,1}, {-1,0}, {1,0}};
    int count = 0;
    int nx, ny;

    visited[x][y] = 1;
    count = rand() % 4;

    for(int i=0; i<count; i++)
    {
        nx = x + dir[i][0];
        ny = y + dir[i][1];

        if(nx >= 0 && nx < 20 && ny >= 0 && ny < 20 && visited[nx][ny] == 0)
        {
            maze[nx][ny] = 1;
            generateMaze(nx, ny);
        }
    }
}

int main()
{
    srand(time(NULL));

    int playerX = 0, playerY = 0;

    // generate maze
    generateMaze(0, 0);

    // print maze
    for(int i=0; i<20; i++)
    {
        for(int j=0; j<20; j++)
        {
            if(maze[i][j] == 1)
                printf("X ");
            else
                printf("_ ");
        }
        printf("\n");
    }

    // move player
    while(1)
    {
        printf("Enter direction (w/a/s/d): ");
        char dir;
        scanf("%c", &dir);

        switch(dir)
        {
            case 'w':
                if(playerX > 0 && maze[playerX-1][playerY] == 0)
                    playerX--;
                break;

            case 'a':
                if(playerY > 0 && maze[playerX][playerY-1] == 0)
                    playerY--;
                break;

            case's':
                if(playerX < 19 && maze[playerX+1][playerY] == 0)
                    playerX++;
                break;

            case 'd':
                if(playerY < 19 && maze[playerX][playerY+1] == 0)
                    playerY++;
                break;

            default:
                printf("Invalid direction.\n");
        }

        // check if player reached end of maze
        if(playerX == 19 && playerY == 19)
        {
            printf("Congratulations! You reached the end of the maze.\n");
            break;
        }
    }

    return 0;
}