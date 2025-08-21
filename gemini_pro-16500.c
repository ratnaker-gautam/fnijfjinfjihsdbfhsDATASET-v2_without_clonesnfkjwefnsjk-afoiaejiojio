//GEMINI-pro DATASET v1.0 Category: Pathfinding algorithms ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAP_WIDTH  100
#define MAP_HEIGHT 100

#define START_X  0
#define START_Y  0
#define GOAL_X  99
#define GOAL_Y  99

#define OBSTACLE  '#'
#define PATH  '.'
#define VISITED  'V'
#define START  'S'
#define GOAL  'G'

int map[MAP_WIDTH][MAP_HEIGHT];

int dx[] = {-1, 0, 1, 0};
int dy[] = {0, 1, 0, -1};

int queue[MAP_WIDTH * MAP_HEIGHT][2];
int front, rear;

int main()
{
    srand(time(NULL));

    // Generate a random map
    for (int i = 0; i < MAP_WIDTH; i++)
    {
        for (int j = 0; j < MAP_HEIGHT; j++)
        {
            if (rand() % 100 < 20)
            {
                map[i][j] = OBSTACLE;
            }
            else
            {
                map[i][j] = PATH;
            }
        }
    }

    // Set the start and goal positions
    map[START_X][START_Y] = START;
    map[GOAL_X][GOAL_Y] = GOAL;

    // Initialize the queue
    front = 0;
    rear = 0;

    // Add the start position to the queue
    queue[rear][0] = START_X;
    queue[rear][1] = START_Y;
    rear++;

    // While the queue is not empty
    while (front != rear)
    {
        // Get the current position from the queue
        int x = queue[front][0];
        int y = queue[front][1];
        front++;

        // Check if the current position is the goal
        if (x == GOAL_X && y == GOAL_Y)
        {
            // Found the path!
            break;
        }

        // Mark the current position as visited
        map[x][y] = VISITED;

        // Check each of the four directions (up, right, down, left)
        for (int i = 0; i < 4; i++)
        {
            int nx = x + dx[i];
            int ny = y + dy[i];

            // Check if the new position is valid and not an obstacle
            if (nx >= 0 && nx < MAP_WIDTH && ny >= 0 && ny < MAP_HEIGHT && map[nx][ny] != OBSTACLE && map[nx][ny] != VISITED)
            {
                // Add the new position to the queue
                queue[rear][0] = nx;
                queue[rear][1] = ny;
                rear++;
            }
        }
    }

    // Print the map with the path marked
    for (int i = 0; i < MAP_WIDTH; i++)
    {
        for (int j = 0; j < MAP_HEIGHT; j++)
        {
            printf("%c", map[i][j]);
        }
        printf("\n");
    }

    return 0;
}