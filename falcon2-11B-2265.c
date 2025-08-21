//Falcon2-11B DATASET v1.0 Category: Procedurally Generated Maze ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main()
{
    int rows = 10;
    int cols = 10;
    int wall[rows][cols];
    int x, y, dx, dy, i, j;
    char maze[rows][cols];

    // Initialize wall array
    for (i = 0; i < rows; i++) {
        for (j = 0; j < cols; j++) {
            wall[i][j] = 0;
        }
    }

    // Set starting point
    wall[0][0] = 1;
    wall[0][1] = 1;
    wall[0][cols-1] = 1;
    wall[rows-1][cols-1] = 1;
    wall[rows-1][cols-2] = 1;
    wall[rows-1][cols-3] = 1;
    wall[rows-2][cols-2] = 1;
    wall[rows-2][cols-3] = 1;
    wall[rows-3][cols-3] = 1;

    // Set up maze generation
    srand(time(NULL));
    for (i = 0; i < rows; i++) {
        for (j = 0; j < cols; j++) {
            if (wall[i][j] == 0) {
                x = rand() % cols;
                y = rand() % rows;
                dx = x - j;
                dy = y - i;
                while (dx > 0 && wall[y-1][x-1] == 1) {
                    dx -= 1;
                }
                while (dx < 0 && wall[y+1][x+1] == 1) {
                    dx += 1;
                }
                while (dy > 0 && wall[y-1][x-1] == 1) {
                    dy -= 1;
                }
                while (dy < 0 && wall[y+1][x+1] == 1) {
                    dy += 1;
                }
                maze[y][x] = '*';
                wall[y][x] = 1;
            }
        }
    }

    // Print the maze
    printf("Maze: \n");
    for (i = 0; i < rows; i++) {
        for (j = 0; j < cols; j++) {
            if (maze[i][j] == '*') {
                printf("  %c ", maze[i][j]);
            } else {
                printf(" . ");
            }
        }
        printf("\n");
    }

    // Print the wall array
    printf("\nWall Array: \n");
    for (i = 0; i < rows; i++) {
        for (j = 0; j < cols; j++) {
            printf("%d ", wall[i][j]);
        }
        printf("\n");
    }

    return 0;
}