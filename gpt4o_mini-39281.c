//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10

#define WALL '#'
#define PATH ' '

typedef struct {
    int x, y;
} Position;

char maze[HEIGHT][WIDTH];

void initializeMaze() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i % 2 == 0 || j % 2 == 0) {
                maze[i][j] = WALL;
            } else {
                maze[i][j] = PATH;
            }
        }
    }
}

void carvePath(Position pos) {
    int directions[4][2] = {
        { 2, 0 },   // Down
        { 0, 2 },   // Right
        { -2, 0 },  // Up
        { 0, -2 }   // Left
    };

    // Shuffle directions
    for (int i = 0; i < 4; i++) {
        int randIndex = rand() % 4;
        int tempX = directions[i][0];
        int tempY = directions[i][1];
        directions[i][0] = directions[randIndex][0];
        directions[i][1] = directions[randIndex][1];
        directions[randIndex][0] = tempX;
        directions[randIndex][1] = tempY;
    }

    for (int i = 0; i < 4; i++) {
        Position newPos = { pos.x + directions[i][0], pos.y + directions[i][1] };
        
        if (newPos.x >= 1 && newPos.x < HEIGHT - 1 && newPos.y >= 1 && newPos.y < WIDTH - 1 && 
            maze[newPos.x][newPos.y] == PATH) {

            maze[pos.x + directions[i][0] / 2][pos.y + directions[i][1] / 2] = PATH;
            maze[newPos.x][newPos.y] = PATH;

            carvePath(newPos);
        }
    }
}

void printMaze() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            putchar(maze[i][j]);
        }
        putchar('\n');
    }
}

int main() {
    srand(time(NULL));

    initializeMaze();
    Position start = { 1, 1 };
    carvePath(start);

    maze[1][0] = PATH;  // Entrance
    maze[HEIGHT - 2][WIDTH - 1] = PATH; // Exit

    printMaze();
    
    return 0;
}