//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 21
#define HEIGHT 21

#define WALL '#'
#define PATH ' '

char maze[HEIGHT][WIDTH];

void initMaze() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            maze[y][x] = WALL;
        }
    }
}

void carvePath(int x, int y) {
    int dx, dy;
    int directions[4][2] = {
        { 0, 2}, // down
        { 2, 0}, // right
        { 0, -2}, // up
        {-2, 0}  // left
    };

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
        dx = directions[i][0];
        dy = directions[i][1];
        int nx = x + dx;
        int ny = y + dy;
        if (nx > 0 && nx < WIDTH && ny > 0 && ny < HEIGHT && maze[ny][nx] == WALL) {
            // Carve the path
            maze[y + dy / 2][x + dx / 2] = PATH;
            maze[ny][nx] = PATH;
            carvePath(nx, ny);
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

int main() {
    srand(time(NULL));
    initMaze();

    // Start carving from a random position
    int startX = 1 + (rand() % ((WIDTH - 2) / 2)) * 2;
    int startY = 1 + (rand() % ((HEIGHT - 2) / 2)) * 2;

    maze[startY][startX] = PATH;
    carvePath(startX, startY);

    printMaze();
    return 0;
}