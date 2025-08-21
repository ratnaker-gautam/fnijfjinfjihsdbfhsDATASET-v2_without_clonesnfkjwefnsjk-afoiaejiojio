//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define WIDTH 20
#define HEIGHT 10
#define WALL '#'
#define PATH ' '

typedef struct {
    int x;
    int y;
} Point;

void initializeMaze(char maze[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            maze[i][j] = WALL;
        }
    }
}

void carvePath(char maze[HEIGHT][WIDTH], Point start) {
    int directions[4][2] = {{0, 2}, {2, 0}, {0, -2}, {-2, 0}};
    Point stack[WIDTH * HEIGHT];
    int stackSize = 0;

    // Add start point into the stack
    stack[stackSize++] = start;
    maze[start.y][start.x] = PATH;

    while (stackSize > 0) {
        Point current = stack[--stackSize];
        int validDirections[4];
        int count = 0;

        // Check all possible directions
        for (int i = 0; i < 4; i++) {
            int nx = current.x + directions[i][0];
            int ny = current.y + directions[i][1];
            if (nx > 0 && nx < WIDTH - 1 && ny > 0 && ny < HEIGHT - 1 && maze[ny][nx] == WALL) {
                validDirections[count++] = i;
            }
        }

        if (count > 0) {
            // Pick a random direction from the valid ones
            int dir = validDirections[rand() % count];
            int nx = current.x + directions[dir][0];
            int ny = current.y + directions[dir][1];
            
            // Carve the path
            maze[ny][nx] = PATH;
            maze[current.y + directions[dir][1] / 2][current.x + directions[dir][0] / 2] = PATH;

            // Push the current point back to stack
            stack[stackSize++] = current;
            // Push the new point onto the stack
            stack[stackSize++] = (Point){nx, ny};
        }
    }
}

void printMaze(char maze[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", maze[i][j]);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    char maze[HEIGHT][WIDTH];

    initializeMaze(maze);
    carvePath(maze, (Point){1, 1});
    printMaze(maze);

    return 0;
}