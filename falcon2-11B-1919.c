//Falcon2-11B DATASET v1.0 Category: Procedurally Generated Maze ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROWS 30
#define MAX_COLS 30

#define WALL '#'
#define PATH '.'

int main(int argc, char **argv) {
    srand(time(NULL));

    char maze[MAX_ROWS][MAX_COLS];
    int rows, cols, x, y;

    printf("Generating maze...\n");

    // Initialize the maze
    for (rows = 0; rows < MAX_ROWS; rows++) {
        for (cols = 0; cols < MAX_COLS; cols++) {
            maze[rows][cols] = WALL;
        }
    }

    // Create a path from the top-left corner to the bottom-right corner
    for (rows = 0; rows < MAX_ROWS; rows++) {
        for (cols = 0; cols < MAX_COLS; cols++) {
            if (cols == MAX_COLS - 1) {
                maze[rows][cols] = PATH;
            } else {
                int random_choice = rand() % 2;
                if (random_choice == 0) {
                    maze[rows][cols] = PATH;
                } else {
                    maze[rows][cols] = WALL;
                }
            }
        }
    }

    // Print the maze
    printf("Maze:\n");
    for (rows = 0; rows < MAX_ROWS; rows++) {
        for (cols = 0; cols < MAX_COLS; cols++) {
            printf("%c", maze[rows][cols]);
        }
        printf("\n");
    }

    return 0;
}