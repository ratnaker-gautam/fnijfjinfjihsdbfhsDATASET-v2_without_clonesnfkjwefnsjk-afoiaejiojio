//Falcon2-11B DATASET v1.0 Category: Procedurally Generated Maze ; Style: distributed
#include <stdio.h>
#include <stdlib.h>

int main()
{
    // Initialize variables
    int rows = 10;
    int cols = 10;
    int maze[rows][cols];
    int row_start, col_start, row_end, col_end;
    int row_count, col_count;

    // Initialize maze
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            maze[i][j] = -1;
        }
    }

    // Start and end coordinates
    row_start = (rand() % (rows - 1)) + 1;
    col_start = (rand() % (cols - 1)) + 1;
    row_end = (rand() % (rows - 1)) + 1;
    col_end = (rand() % (cols - 1)) + 1;

    // Create the maze using depth-first search
    maze[row_start][col_start] = 0;
    row_count = col_count = 0;
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            if (maze[i][j] == -1)
            {
                int dir = 0;
                for (int k = 0; k < 4; k++)
                {
                    int new_row = i + (dir == 0? 1 : -1);
                    int new_col = j + (dir == 1? 1 : -1);

                    if (new_row >= 0 && new_row < rows && new_col >= 0 && new_col < cols)
                    {
                        if (maze[new_row][new_col] == -1)
                        {
                            maze[new_row][new_col] = 0;
                            dir = 1;
                            break;
                        }
                    }
                }
                if (dir == 0)
                {
                    row_count++;
                }
                else
                {
                    col_count++;
                }
            }
        }
    }

    // Print the maze
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            if (maze[i][j] == 0)
            {
                printf(" ");
            }
            else if (maze[i][j] == row_count)
            {
                printf("R");
            }
            else if (maze[i][j] == col_count)
            {
                printf("C");
            }
            else if (maze[i][j] == row_start)
            {
                printf("S");
            }
            else if (maze[i][j] == row_end)
            {
                printf("E");
            }
            else
            {
                printf("#");
            }
        }
        printf("\n");
    }

    return 0;
}