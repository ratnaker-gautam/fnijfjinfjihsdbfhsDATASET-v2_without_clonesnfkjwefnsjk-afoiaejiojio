//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10

// A cell in the maze
typedef struct cell
{
    int x, y;
    int walls[4]; // 0: left, 1: top, 2: right, 3: bottom
} cell;

// The maze
cell maze[WIDTH][HEIGHT];

// Generate a random maze using Depth-First Search
void generate_maze()
{
    // Initialize the maze
    for (int i = 0; i < WIDTH; i++)
    {
        for (int j = 0; j < HEIGHT; j++)
        {
            maze[i][j].x = i;
            maze[i][j].y = j;
            for (int k = 0; k < 4; k++)
            {
                maze[i][j].walls[k] = 1;
            }
        }
    }

    // Choose a starting cell
    int x = rand() % WIDTH;
    int y = rand() % HEIGHT;

    // Create a stack of cells to visit
    cell stack[WIDTH * HEIGHT];
    int top = 0;

    // Push the starting cell onto the stack
    stack[top++] = maze[x][y];

    // While the stack is not empty
    while (top > 0)
    {
        // Pop the top cell from the stack
        cell c = stack[--top];

        // Mark the cell as visited
        c.walls[0] = c.walls[1] = c.walls[2] = c.walls[3] = 0;

        // Get a list of unvisited neighbors
        int neighbors[4];
        int num_neighbors = 0;
        if (c.x > 0 && maze[c.x - 1][c.y].walls[2] == 1)
        {
            neighbors[num_neighbors++] = -1;
        }
        if (c.y > 0 && maze[c.x][c.y - 1].walls[3] == 1)
        {
            neighbors[num_neighbors++] = -2;
        }
        if (c.x < WIDTH - 1 && maze[c.x + 1][c.y].walls[0] == 1)
        {
            neighbors[num_neighbors++] = 1;
        }
        if (c.y < HEIGHT - 1 && maze[c.x][c.y + 1].walls[1] == 1)
        {
            neighbors[num_neighbors++] = 2;
        }

        // If there are unvisited neighbors
        if (num_neighbors > 0)
        {
            // Choose a random neighbor
            int n = rand() % num_neighbors;
            int dx = 0, dy = 0;
            switch (neighbors[n])
            {
            case -1:
                dx = -1;
                break;
            case -2:
                dy = -1;
                break;
            case 1:
                dx = 1;
                break;
            case 2:
                dy = 1;
                break;
            }

            // Push the neighbor onto the stack
            stack[top++] = maze[c.x + dx][c.y + dy];

            // Remove the wall between the two cells
            maze[c.x][c.y].walls[n + (n < 0 ? 2 : 0)] = 0;
            maze[c.x + dx][c.y + dy].walls[n + (n < 0 ? 0 : 2)] = 0;
        }
    }
}

// Print the maze to the console
void print_maze()
{
    for (int i = 0; i < WIDTH; i++)
    {
        for (int j = 0; j < HEIGHT; j++)
        {
            if (maze[i][j].walls[0])
            {
                printf("|");
            }
            else
            {
                printf(" ");
            }
        }
        printf("|\n");

        for (int j = 0; j < HEIGHT; j++)
        {
            if (maze[i][j].walls[3])
            {
                printf("+");
            }
            else
            {
                printf(" ");
            }
        }
        printf("+\n");
    }
}

// Main function
int main()
{
    // Seed the random number generator
    srand(time(NULL));

    // Generate the maze
    generate_maze();

    // Print the maze to the console
    print_maze();

    return 0;
}