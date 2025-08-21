//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 21
#define HEIGHT 21
#define WALL '#'
#define PATH ' '

typedef struct {
    int x;
    int y;
} Position;

char maze[HEIGHT][WIDTH];

void initializeMaze() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x % 2 == 0 || y % 2 == 0) {
                maze[y][x] = WALL; // Create walls
            } else {
                maze[y][x] = PATH; // Create paths
            }
        }
    }
}

void carveMaze(int x, int y) {
    int directions[4][2] = {
        {2, 0},  // Down
        {-2, 0}, // Up
        {0, 2},  // Right
        {0, -2}  // Left
    };

    // Randomly shuffle directions
    for (int i = 0; i < 4; i++) {
        int j = rand() % 4;
        int tempX = directions[i][0];
        int tempY = directions[i][1];
        directions[i][0] = directions[j][0];
        directions[i][1] = directions[j][1];
        directions[j][0] = tempX;
        directions[j][1] = tempY;
    }

    for (int i = 0; i < 4; i++) {
        int nx = x + directions[i][0];
        int ny = y + directions[i][1];

        // Check bounds
        if (nx > 0 && nx < WIDTH && ny > 0 && ny < HEIGHT) {
            if (maze[ny][nx] == PATH) {
                // Carve a wall between the current cell and the chosen cell
                maze[y + (ny - y) / 2][x + (nx - x) / 2] = PATH;
                maze[ny][nx] = PATH; // Mark the new cell as part of the path
                carveMaze(nx, ny); // Recurse into the new cell
            }
        }
    }
}

void printMaze() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            putchar(maze[y][x]);
        }
        putchar('\n');
    }
}

Position findStart() {
    Position start = {1, 1}; // Start position
    maze[start.y][start.x] = 'S'; // Mark the start
    return start;
}

int main() {
    srand(time(NULL)); // Seed random number generator

    initializeMaze();
    carveMaze(1, 1); // Start carving from (1, 1)

    Position start = findStart();
    maze[HEIGHT - 2][WIDTH - 2] = 'E'; // Mark the end position

    printMaze();

    printf("Maze generated! Start at (1,1) and reach the End at (%d,%d)\n", WIDTH - 2, HEIGHT - 2);
    return 0;
}