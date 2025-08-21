//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 21
#define HEIGHT 21

#define WALL 'X'
#define PATH ' '

typedef struct {
    int x, y;
} Cell;

void initializeMaze(char maze[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            maze[i][j] = (i % 2 == 1 && j % 2 == 1) ? PATH : WALL;
        }
    }
}

void carvePath(char maze[HEIGHT][WIDTH], int x, int y) {
    Cell directions[4] = {
        {0, 2}, {2, 0}, {0, -2}, {-2, 0}
    };
    // Shuffle directions
    for (int i = 0; i < 4; i++) {
        int r = rand() % 4;
        Cell temp = directions[i];
        directions[i] = directions[r];
        directions[r] = temp;
    }
    
    for (int i = 0; i < 4; i++) {
        int newX = x + directions[i].x;
        int newY = y + directions[i].y;

        if (newX < 0 || newX >= HEIGHT || newY < 0 || newY >= WIDTH) 
            continue;
        
        if (maze[newX][newY] == PATH) 
            continue;
        
        maze[newX][newY] = PATH;
        maze[x + directions[i].x / 2][y + directions[i].y / 2] = PATH;

        carvePath(maze, newX, newY);
    }
}

void printMaze(char maze[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            putchar(maze[i][j]);
        }
        putchar('\n');
    }
}

int main() {
    char maze[HEIGHT][WIDTH];
    srand(time(NULL));

    initializeMaze(maze);
    carvePath(maze, 1, 1);
    printMaze(maze);

    return 0;
}