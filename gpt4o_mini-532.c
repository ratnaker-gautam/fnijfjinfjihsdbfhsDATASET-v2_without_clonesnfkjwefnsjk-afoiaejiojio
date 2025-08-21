//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10

#define WALL '#'
#define PATH ' '

typedef struct {
    int x, y;
} Point;

Point directions[] = {
    {0, 1},   // Right
    {1, 0},   // Down
    {0, -1},  // Left
    {-1, 0}   // Up
};

char maze[HEIGHT][WIDTH];

void initializeMaze() {
    for(int i = 0; i < HEIGHT; i++) {
        for(int j = 0; j < WIDTH; j++) {
            if (i % 2 == 1 && j % 2 == 1) {
                maze[i][j] = PATH; // Open path
            } else {
                maze[i][j] = WALL; // A wall
            }
        }
    }
}

void carveMaze(int x, int y) {
    int dir_count = 4;
    int temp;
    
    for(int i = 0; i < dir_count; i++) {
        temp = rand() % dir_count;
        Point temp_dir = directions[temp];
        directions[temp] = directions[i];
        directions[i] = temp_dir;
    }

    for (int d = 0; d < dir_count; d++) {
        int dx = directions[d].x;
        int dy = directions[d].y;
        int nx = x + dx * 2;
        int ny = y + dy * 2;

        if (nx > 0 && nx < WIDTH && ny > 0 && ny < HEIGHT && maze[ny][nx] == PATH) {
            maze[y + dy][x + dx] = PATH;
            carveMaze(nx, ny);
        }
    }
}

void printMaze() {
    for(int i = 0; i < HEIGHT; i++) {
        for(int j = 0; j < WIDTH; j++) {
            putchar(maze[i][j]);
        }
        putchar('\n');
    }
}

void generateMaze() {
    initializeMaze();
    carveMaze(1, 1);
}

int main() {
    srand(time(NULL));
    
    generateMaze();
    printMaze();

    return 0;
}