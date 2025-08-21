//Falcon2-11B DATASET v1.0 Category: Procedurally Generated Maze ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the size of the maze
#define MAZE_SIZE 20

// Define the direction constants
#define UP 0
#define DOWN 1
#define LEFT 2
#define RIGHT 3

// Define the start and end positions
#define START_X 5
#define START_Y 0
#define END_X 19
#define END_Y 19

// Define the maze array
int maze[MAZE_SIZE][MAZE_SIZE];

// Define the visited array
int visited[MAZE_SIZE][MAZE_SIZE];

// Function to initialize the maze
void initializeMaze()
{
    srand(time(NULL));

    // Fill the maze with walls
    for (int i = 0; i < MAZE_SIZE; i++)
    {
        for (int j = 0; j < MAZE_SIZE; j++)
        {
            maze[i][j] = 1;
            visited[i][j] = 0;
        }
    }

    // Create a path from the start to the end
    for (int i = 0; i < MAZE_SIZE; i++)
    {
        maze[i][START_Y] = 0;
        maze[START_X][i] = 0;
    }

    for (int i = 0; i < MAZE_SIZE; i++)
    {
        maze[END_X][i] = 0;
        maze[i][END_Y] = 0;
    }
}

// Function to find the shortest path from the start to the end
void findShortestPath()
{
    int startX = START_X;
    int startY = START_Y;
    int endX = END_X;
    int endY = END_Y;

    int dx[4] = {1, 0, -1, 0};
    int dy[4] = {0, 1, 0, -1};

    int currentX = startX;
    int currentY = startY;

    int pathX[4];
    int pathY[4];

    int visitedX[4];
    int visitedY[4];

    int i = 0;
    while (currentX!= endX || currentY!= endY)
    {
        pathX[i] = currentX;
        pathY[i] = currentY;

        visitedX[i] = maze[currentX][currentY];
        visitedY[i] = maze[currentX][currentY];

        for (int j = 0; j < 4; j++)
        {
            int newX = currentX + dx[j];
            int newY = currentY + dy[j];

            if (maze[newX][newY] == 1 || visitedX[i] == 1 || visitedY[i] == 1)
            {
                continue;
            }

            maze[newX][newY] = maze[currentX][currentY] + 1;
            visitedX[i] = maze[currentX][currentY] + 1;
            visitedY[i] = maze[currentX][currentY] + 1;

            currentX = newX;
            currentY = newY;

            i++;
        }

        maze[currentX][currentY] = maze[currentX][currentY] + 1;
    }

    printf("The shortest path is: (%d, %d) -> (%d, %d) -> (%d, %d) -> (%d, %d) -> (%d, %d)\n", pathX[0], pathY[0], pathX[1], pathY[1], pathX[2], pathY[2], pathX[3], pathY[3], endX, endY);
}

// Main function
int main()
{
    initializeMaze();
    findShortestPath();

    return 0;
}