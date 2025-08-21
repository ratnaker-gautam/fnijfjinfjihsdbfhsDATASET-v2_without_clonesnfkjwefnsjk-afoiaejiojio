//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 20
#define WALL '#'
#define PATH ' '
#define START 'S'
#define END 'E'

typedef struct {
    int x;
    int y;
} Position;

char maze[HEIGHT][WIDTH];
Position start, end;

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
    int dx, dy, dir, r, count = 0;
    int directions[4][2] = { {0, 2}, {0, -2}, {2, 0}, {-2, 0} }; // Right, Left, Down, Up
    
    for (int i = 0; i < 4; i++) {
        r = rand() % (4 - i);
        if (r != i) {
            dx = directions[i][0]; 
            dy = directions[i][1];
            directions[i][0] = directions[4 - 1][0]; 
            directions[i][1] = directions[4 - 1][1];
            directions[4 - 1][0] = dx; 
            directions[4 - 1][1] = dy;
        }
    }
    
    for (int i = 0; i < 4; i++) {
        dx = directions[i][0]; 
        dy = directions[i][1];
        if (x + dx > 0 && y + dy > 0 && x + dx < WIDTH && y + dy < HEIGHT) {
            if (maze[y + dy][x + dx] == PATH) {
                maze[y + dy][x + dx] = WALL;
                maze[y + dy / 2][x + dx / 2] = WALL; // Carve through
                carvePath(x + dx, y + dy);
            }
        }
    }
}

void generateMaze() {
    srand(time(0));
    initializeMaze();
    carvePath(1, 1);
    
    start.x = 1;
    start.y = 1;
    end.x = WIDTH - 2;
    end.y = HEIGHT - 2;
    
    maze[start.y][start.x] = START;
    maze[end.y][end.x] = END;
}

void displayMaze() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            putchar(maze[y][x]);
        }
        putchar('\n');
    }
}

int main() {
    generateMaze();
    displayMaze();
    
    return 0;
}