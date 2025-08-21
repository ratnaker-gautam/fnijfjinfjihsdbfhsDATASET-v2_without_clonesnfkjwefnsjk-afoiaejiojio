//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 20

#define WALL '#'
#define PATH ' '
#define START 'S'
#define END 'E'

char maze[HEIGHT][WIDTH];

void initializeMaze() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x % 2 == 0 || y % 2 == 0) {
                maze[y][x] = WALL;
            } else {
                maze[y][x] = PATH;
            }
        }
    }
}

void carvePath(int x, int y) {
    int directions[4][2] = {
        {2, 0},   // right
        {0, 2},   // down
        {-2, 0},  // left
        {0, -2}   // up
    };

    // Shuffle the directions
    for (int i = 0; i < 4; i++) {
        int j = rand() % 4;
        int temp0 = directions[i][0];
        int temp1 = directions[i][1];
        directions[i][0] = directions[j][0];
        directions[i][1] = directions[j][1];
        directions[j][0] = temp0;
        directions[j][1] = temp1;
    }

    for (int i = 0; i < 4; i++) {
        int newX = x + directions[i][0];
        int newY = y + directions[i][1];
        if (newX > 0 && newX < WIDTH && newY > 0 && newY < HEIGHT && maze[newY][newX] == PATH) {
            maze[y + directions[i][1] / 2][x + directions[i][0] / 2] = PATH;
            carvePath(newX, newY);
        }
    }
}

void generateMaze() {
    initializeMaze();
    carvePath(1, 1);
    maze[1][1] = START; // Starting point
    maze[HEIGHT - 2][WIDTH - 2] = END; // Ending point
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
    generateMaze();
    printMaze();

    return 0;
}