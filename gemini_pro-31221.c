//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAZE_WIDTH  10
#define MAZE_HEIGHT 10

#define WALL_CHAR '#'
#define SPACE_CHAR ' '
#define START_CHAR 'S'
#define END_CHAR 'E'

// The maze data structure
char maze[MAZE_HEIGHT][MAZE_WIDTH];

// The starting coordinates
int start_x, start_y;

// The ending coordinates
int end_x, end_y;

// Function to generate a random maze
void generate_maze()
{
    // Set all cells to walls
    for (int i = 0; i < MAZE_HEIGHT; i++)
    {
        for (int j = 0; j < MAZE_WIDTH; j++)
        {
            maze[i][j] = WALL_CHAR;
        }
    }

    // Generate the starting and ending coordinates
    start_x = rand() % MAZE_WIDTH;
    start_y = rand() % MAZE_HEIGHT;
    end_x = rand() % MAZE_WIDTH;
    end_y = rand() % MAZE_HEIGHT;

    // Create a stack to store the cells that have been visited
    int stack[MAZE_WIDTH * MAZE_HEIGHT];
    int stack_size = 0;

    // Add the starting cell to the stack
    stack[stack_size++] = start_x + MAZE_WIDTH * start_y;

    // While the stack is not empty
    while (stack_size > 0)
    {
        // Pop the top cell from the stack
        int cell = stack[--stack_size];

        // Get the x and y coordinates of the cell
        int x = cell % MAZE_WIDTH;
        int y = cell / MAZE_WIDTH;

        // If the cell is not a wall
        if (maze[y][x] != WALL_CHAR)
        {
            // Mark the cell as a space
            maze[y][x] = SPACE_CHAR;

            // Add the neighboring cells to the stack
            if (x > 0) stack[stack_size++] = (x - 1) + MAZE_WIDTH * y;
            if (y > 0) stack[stack_size++] = x + MAZE_WIDTH * (y - 1);
            if (x < MAZE_WIDTH - 1) stack[stack_size++] = (x + 1) + MAZE_WIDTH * y;
            if (y < MAZE_HEIGHT - 1) stack[stack_size++] = x + MAZE_WIDTH * (y + 1);
        }
    }

    // Set the starting and ending cells
    maze[start_y][start_x] = START_CHAR;
    maze[end_y][end_x] = END_CHAR;
}

// Function to print the maze
void print_maze()
{
    for (int i = 0; i < MAZE_HEIGHT; i++)
    {
        for (int j = 0; j < MAZE_WIDTH; j++)
        {
            printf("%c", maze[i][j]);
        }
        printf("\n");
    }
}

int main()
{
    // Seed the random number generator
    srand(time(NULL));

    // Generate the maze
    generate_maze();

    // Print the maze
    print_maze();

    return 0;
}