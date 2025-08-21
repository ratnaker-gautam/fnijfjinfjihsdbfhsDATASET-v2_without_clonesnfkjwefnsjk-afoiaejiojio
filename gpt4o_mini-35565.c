//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10

typedef struct {
    int x, y;
} Position;

typedef struct {
    Position *positions;
    int size;
} Path;

void initMaze(char maze[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            maze[y][x] = '#'; // Fill the maze with walls
        }
    }
}

void printMaze(char maze[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            putchar(maze[y][x]);
        }
        putchar('\n');
    }
}

int isInBounds(int x, int y) {
    return (x > 0 && x < WIDTH - 1 && y > 0 && y < HEIGHT - 1);
}

void knockDownWall(char maze[HEIGHT][WIDTH], int x1, int y1, int x2, int y2) {
    int wallX = (x1 + x2) / 2;
    int wallY = (y1 + y2) / 2;
    maze[wallY][wallX] = ' '; // Knock down the wall
}

void generateMaze(char maze[HEIGHT][WIDTH], int x, int y) {
    int directions[4][2] = { {2, 0}, {-2, 0}, {0, 2}, {0, -2} };
    for (int i = 0; i < 4; i++) {
        int j = rand() % 4; // Shuffle the directions
        int tmpX = directions[i][0];
        directions[i][0] = directions[j][0];
        directions[j][0] = tmpX;
        
        int tmpY = directions[i][1];
        directions[i][1] = directions[j][1];
        directions[j][1] = tmpY;
    }
    
    for (int i = 0; i < 4; i++) {
        int newX = x + directions[i][0];
        int newY = y + directions[i][1];
        
        if (isInBounds(newX, newY) && maze[newY][newX] == '#') {
            knockDownWall(maze, x, y, newX, newY);
            maze[newY][newX] = ' '; // Mark the new cell as empty
            generateMaze(maze, newX, newY);
        }
    }
}

int main() {
    srand(time(NULL));
    char maze[HEIGHT][WIDTH];

    initMaze(maze);
    maze[1][1] = ' '; // Start point
    generateMaze(maze, 1, 1);
    
    // Set a goal point at the bottom right corner
    maze[HEIGHT - 2][WIDTH - 2] = 'G';
    
    printMaze(maze);

    return 0;
}