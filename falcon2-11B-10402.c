//Falcon2-11B DATASET v1.0 Category: Procedurally Generated Maze ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WALL 0
#define PATH 1

// Generate a random maze
void generateMaze() {
    int maze[50][50];
    int i, j, n, m;
    int wallCount = 0;

    // Initialize the maze with walls
    for (i = 0; i < 50; i++) {
        for (j = 0; j < 50; j++) {
            maze[i][j] = WALL;
        }
    }

    // Generate the random maze
    srand(time(NULL));
    for (n = 0; n < 5; n++) {
        for (m = 0; m < 5; m++) {
            if (rand() % 2 == 0) {
                if (maze[n + 1][m] == WALL && maze[n][m] == WALL) {
                    maze[n][m] = PATH;
                } else {
                    wallCount++;
                }
            } else if (rand() % 2 == 0) {
                if (maze[n][m + 1] == WALL && maze[n][m] == WALL) {
                    maze[n][m] = PATH;
                } else {
                    wallCount++;
                }
            }
        }
    }

    // Print the generated maze
    for (i = 0; i < 50; i++) {
        for (j = 0; j < 50; j++) {
            if (maze[i][j] == PATH) {
                printf("*");
            } else if (maze[i][j] == WALL) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }

    printf("Number of walls: %d\n", wallCount);
}

int main() {
    generateMaze();
    return 0;
}