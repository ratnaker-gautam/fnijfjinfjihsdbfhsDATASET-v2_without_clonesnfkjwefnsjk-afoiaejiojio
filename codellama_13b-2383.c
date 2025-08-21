//Code Llama-13B DATASET v1.0 Category: Procedurally Generated Maze ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAZE_WIDTH 20
#define MAZE_HEIGHT 10
#define WALL_CHAR '#'
#define PATH_CHAR ' '

void generate_maze(char maze[MAZE_HEIGHT][MAZE_WIDTH]) {
    int i, j, k, l;

    // Initialize the maze
    for (i = 0; i < MAZE_HEIGHT; i++) {
        for (j = 0; j < MAZE_WIDTH; j++) {
            maze[i][j] = WALL_CHAR;
        }
    }

    // Randomly generate a path through the maze
    for (k = 0; k < 50; k++) {
        i = rand() % MAZE_HEIGHT;
        j = rand() % MAZE_WIDTH;
        maze[i][j] = PATH_CHAR;

        // If the path goes out of bounds, break the loop
        if (i == 0 || j == 0 || i == MAZE_HEIGHT - 1 || j == MAZE_WIDTH - 1) {
            break;
        }

        // If the path intersects with an existing path, break the loop
        if (maze[i - 1][j] == PATH_CHAR || maze[i][j - 1] == PATH_CHAR || maze[i + 1][j] == PATH_CHAR || maze[i][j + 1] == PATH_CHAR) {
            break;
        }
    }

    // Print the maze
    for (i = 0; i < MAZE_HEIGHT; i++) {
        for (j = 0; j < MAZE_WIDTH; j++) {
            printf("%c", maze[i][j]);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    char maze[MAZE_HEIGHT][MAZE_WIDTH];
    generate_maze(maze);
    return 0;
}