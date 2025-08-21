//Falcon2-11B DATASET v1.0 Category: Pathfinding algorithms ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_ROWS 20
#define MAX_COLS 20
#define TRUE 1
#define FALSE 0

// Function to print the maze
void printMaze(int maze[][MAX_ROWS])
{
    for (int i = 0; i < MAX_ROWS; i++)
    {
        for (int j = 0; j < MAX_COLS; j++)
        {
            if (maze[i][j] == TRUE)
                printf("X");
            else
                printf(" ");
        }
        printf("\n");
    }
}

// Function to check if a cell is valid
bool isValid(int row, int col, int maze[][MAX_ROWS])
{
    if (row < 0 || row >= MAX_ROWS || col < 0 || col >= MAX_COLS || maze[row][col] == TRUE)
        return FALSE;
    return TRUE;
}

// Function to find the path
void findPath(int maze[][MAX_ROWS], int rows, int cols)
{
    int startRow = 0, startCol = 0;
    int endRow = rows - 1, endCol = cols - 1;
    int dir[4] = {1, 0, -1, 0};
    int row, col;
    int i, j;
    bool visited[MAX_ROWS][MAX_COLS];

    for (i = 0; i < MAX_ROWS; i++)
    {
        for (j = 0; j < MAX_COLS; j++)
            visited[i][j] = FALSE;
    }

    // Check if start and end positions are valid
    if (isValid(startRow, startCol, maze) && isValid(endRow, endCol, maze))
    {
        // Mark the start and end positions as visited
        visited[startRow][startCol] = TRUE;
        visited[endRow][endCol] = TRUE;

        // Mark all other positions as unvisited
        for (i = 0; i < MAX_ROWS; i++)
        {
            for (j = 0; j < MAX_COLS; j++)
            {
                if (maze[i][j] == TRUE)
                    visited[i][j] = TRUE;
            }
        }

        // Create a list of open cells
        int openCells[MAX_ROWS][MAX_COLS];
        int numOpenCells = 0;

        // Loop until all open cells are visited
        while (numOpenCells > 0)
        {
            // Find the cell with the lowest f-value (f-value = g-value + h-value)
            int minRow = -1, minCol = -1;
            for (i = 0; i < MAX_ROWS; i++)
            {
                for (j = 0; j < MAX_COLS; j++)
                {
                    if (visited[i][j] == FALSE && openCells[i][j]!= -1)
                    {
                        if (minRow == -1 || openCells[minRow][minCol] > openCells[i][j])
                        {
                            minRow = i;
                            minCol = j;
                        }
                    }
                }
            }

            // Add the cell to the closed list
            if (minRow!= -1)
            {
                maze[minRow][minCol] = TRUE;
                visited[minRow][minCol] = TRUE;

                // Mark the neighboring cells as open
                for (i = 0; i < 4; i++)
                {
                    row = minRow + dir[i];
                    col = minCol + dir[i + 1];

                    if (isValid(row, col, maze) && openCells[row][col]!= -1)
                        openCells[row][col] = openCells[minRow][minCol] + 1;
                }

                // Decrement the number of open cells
                numOpenCells--;
            }
        }
    }
}

int main()
{
    int maze[MAX_ROWS][MAX_COLS];

    // Initialize the maze
    for (int i = 0; i < MAX_ROWS; i++)
    {
        for (int j = 0; j < MAX_COLS; j++)
        {
            maze[i][j] = FALSE;
        }
    }

    // Create a path from (0, 0) to (19, 19)
    maze[0][0] = TRUE;
    maze[19][19] = TRUE;
    findPath(maze, MAX_ROWS, MAX_COLS);

    // Print the maze
    printMaze(maze);

    return 0;
}