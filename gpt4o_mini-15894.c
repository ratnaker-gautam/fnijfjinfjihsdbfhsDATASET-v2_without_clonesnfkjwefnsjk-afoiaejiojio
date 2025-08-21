//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAZE_WIDTH 21
#define MAZE_HEIGHT 21

typedef enum { WALL, PATH } Cell;

typedef struct {
    Cell maze[MAZE_HEIGHT][MAZE_WIDTH];
} Maze;

void initializeMaze(Maze* maze) {
    for (int y = 0; y < MAZE_HEIGHT; y++) {
        for (int x = 0; x < MAZE_WIDTH; x++) {
            if (y % 2 == 0 || x % 2 == 0) {
                maze->maze[y][x] = WALL;
            } else {
                maze->maze[y][x] = PATH;
            }
        }
    }
}

void carvePath(Maze* maze, int x, int y) {
    srand(time(NULL));
    int directions[4][2] = { { 0, -2 }, { 2, 0 }, { 0, 2 }, { -2, 0 } };

    // Shuffle directions
    for (int i = 0; i < 4; i++) {
        int j = rand() % 4;
        int temp[2] = { directions[i][0], directions[i][1] };
        directions[i][0] = directions[j][0];
        directions[i][1] = directions[j][1];
        directions[j][0] = temp[0];
        directions[j][1] = temp[1];
    }

    for (int i = 0; i < 4; i++) {
        int nx = x + directions[i][0];
        int ny = y + directions[i][1];

        // Check bounds and if cell is still a wall
        if (nx > 0 && nx < MAZE_WIDTH && ny > 0 && ny < MAZE_HEIGHT && maze->maze[ny][nx] == WALL) {
            maze->maze[ny][nx] = PATH; // Carve through
            maze->maze[y + directions[i][1] / 2][x + directions[i][0] / 2] = PATH; // Clear wall
            carvePath(maze, nx, ny); // Recursive call
        }
    }
}

void printMaze(const Maze* maze) {
    // Print maze
    printf("The Enigmatic Maze of Baker Street:\n");
    for (int y = 0; y < MAZE_HEIGHT; y++) {
        for (int x = 0; x < MAZE_WIDTH; x++) {
            if (maze->maze[y][x] == WALL) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int main() {
    Maze maze;
    initializeMaze(&maze);
    carvePath(&maze, 1, 1); // Start carving from (1,1)

    printf("Sherlock Holmes and the Case of the Mysterious Maze\n");
    printMaze(&maze);
    printf("\nYour task is to find the hidden clues within the maze...\n");

    return 0;
}