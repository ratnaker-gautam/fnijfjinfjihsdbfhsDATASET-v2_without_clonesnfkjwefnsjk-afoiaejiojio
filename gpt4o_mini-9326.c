//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 21
#define HEIGHT 21

typedef struct {
    int x, y;
} Point;

typedef struct {
    int visited;
    int top_wall, bottom_wall, left_wall, right_wall;
} Cell;

Cell maze[HEIGHT][WIDTH];

void initializeMaze() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            maze[y][x].visited = 0;
            maze[y][x].top_wall = (y == 0) ? 1 : 0;
            maze[y][x].bottom_wall = (y == HEIGHT - 1) ? 1 : 0;
            maze[y][x].left_wall = (x == 0) ? 1 : 0;
            maze[y][x].right_wall = (x == WIDTH - 1) ? 1 : 0;
        }
    }
}

void drawMaze() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (maze[y][x].top_wall) {
                printf("##");
            } else {
                printf("#%c", maze[y][x].visited ? ' ' : '#');
            }
        }
        printf("#\n");
    }
}

int isInBounds(int x, int y) {
    return (x > 0 && x < WIDTH - 1 && y > 0 && y < HEIGHT - 1);
}

void carvePath(int x, int y) {
    maze[y][x].visited = 1;

    Point directions[4] = {
        {0, -1},   // Up
        {0, 1},    // Down
        {-1, 0},   // Left
        {1, 0}     // Right
    };

    for (int i = 0; i < 4; i++) {
        int dir = rand() % 4;
        Point temp = directions[i];
        directions[i] = directions[dir];
        directions[dir] = temp;
    }

    for (int i = 0; i < 4; i++) {
        Point d = directions[i];
        int nx = x + d.x;
        int ny = y + d.y;

        if (isInBounds(nx, ny) && !maze[ny][nx].visited) {
            if (d.x == 0 && d.y == -1) { // Up
                maze[y][x].top_wall = 0;
                maze[ny][nx].bottom_wall = 0;
            } else if (d.x == 0 && d.y == 1) { // Down
                maze[y][x].bottom_wall = 0;
                maze[ny][nx].top_wall = 0;
            } else if (d.x == -1 && d.y == 0) { // Left
                maze[y][x].left_wall = 0;
                maze[ny][nx].right_wall = 0;
            } else if (d.x == 1 && d.y == 0) { // Right
                maze[y][x].right_wall = 0;
                maze[ny][nx].left_wall = 0;
            }
            carvePath(nx, ny);
        }
    }
}

int main() {
    srand(time(NULL));
    initializeMaze();

    // Start carving from an arbitrary point
    carvePath(1, 1);

    // Draw the maze
    drawMaze();

    return 0;
}