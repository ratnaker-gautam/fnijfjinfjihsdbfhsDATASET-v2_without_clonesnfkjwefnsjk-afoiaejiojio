//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 21
#define HEIGHT 21

#define WALL '█'
#define PATH ' '

char maze[HEIGHT][WIDTH];

void initializeMaze() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            // Set walls around the border and internal cells
            if (x % 2 == 0 || y % 2 == 0) {
                maze[y][x] = WALL;
            } else {
                maze[y][x] = PATH;
            }
        }
    }
}

void carvePath(int x, int y) {
    // Directions array: right, down, left, up
    int directions[4][2] = { {2, 0}, {0, 2}, {-2, 0}, {0, -2} };
    
    // Shuffle the directions array
    for (int i = 0; i < 4; i++) {
        int j = rand() % 4;
        int tempX = directions[i][0];
        int tempY = directions[i][1];
        directions[i][0] = directions[j][0];
        directions[i][1] = directions[j][1];
        directions[j][0] = tempX;
        directions[j][1] = tempY;
    }

    // Carving paths
    for (int i = 0; i < 4; i++) {
        int newX = x + directions[i][0];
        int newY = y + directions[i][1];

        if (newX > 0 && newX < WIDTH && newY > 0 && newY < HEIGHT && maze[newY][newX] == PATH) {
            // Carve a wall between the current position and new position
            maze[y + directions[i][1] / 2][x + directions[i][0] / 2] = PATH;
            carvePath(newX, newY);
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
    printf("Welcome to the Maze Generator!\n");

    initializeMaze();

    // Start carving from a random position
    carvePath(1, 1);

    printf("Here's your randomly generated maze:\n");
    printMaze();

    return 0;
}