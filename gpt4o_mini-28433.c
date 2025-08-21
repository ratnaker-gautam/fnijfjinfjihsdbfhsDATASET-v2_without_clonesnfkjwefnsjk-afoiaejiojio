//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define WIDTH 20
#define HEIGHT 15

#define WALL '#'
#define PATH ' '

typedef struct {
    int x, y;
} Position;

char maze[HEIGHT][WIDTH];

void initializeMaze() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x % 2 == 0 || y % 2 == 0) {
                maze[y][x] = WALL; // Create walls
            } else {
                maze[y][x] = PATH; // Create paths
            }
        }
    }
}

void carvePath(int x, int y) {
    int dx[4] = { 2, -2, 0, 0 }; 
    int dy[4] = { 0, 0, 2, -2 }; 
    int dir[4] = { 0, 1, 2, 3 };

    // Shuffle directions to create randomness
    for (int i = 0; i < 4; i++) {
        int j = rand() % 4;
        int tmp = dir[i];
        dir[i] = dir[j];
        dir[j] = tmp;
    }

    for (int i = 0; i < 4; i++) {
        int nx = x + dx[dir[i]];
        int ny = y + dy[dir[i]];

        if (nx > 0 && ny > 0 && nx < WIDTH && ny < HEIGHT && maze[ny][nx] == PATH) {
            maze[y + dy[dir[i] + (i % 2)]] [x + dx[dir[i] + (i % 2)]] = PATH;
            carvePath(nx, ny);
        }
    }
}

void generateMaze() {
    srand(time(NULL));
    initializeMaze();
    carvePath(1, 1); // Start carving from (1,1)
}

void printMaze() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            putchar(maze[y][x]);
        }
        putchar('\n');
    }
}

Position findStart() {
    return (Position) {1, 1}; // starting position
}

Position findEnd() {
    return (Position) {WIDTH - 2, HEIGHT - 2}; // ending position
}

bool isExit(Position pos) {
    return pos.x == WIDTH - 2 && pos.y == HEIGHT - 2;
}

void exploreMaze(Position current) {
    // Recursively explore the maze to find a path
    if (isExit(current)) {
        printf("Exit found at (%d, %d)!\n", current.x, current.y);
        return;
    }
    
    maze[current.y][current.x] = '.'; // Mark the current path
    
    int dx[4] = {0, 0, 1, -1}; 
    int dy[4] = {1, -1, 0, 0}; 
    
    for (int i = 0; i < 4; i++) {
        int nx = current.x + dx[i];
        int ny = current.y + dy[i];

        if (maze[ny][nx] == PATH) {
            exploreMaze((Position) {nx, ny});
            // Uncomment to visualize the path
            // maze[ny][nx] = '.'; 
        }
    }
    maze[current.y][current.x] = PATH; // Unmarking current position to backtrack
}

int main() {
    generateMaze();
    printMaze();

    Position start = findStart();
    exploreMaze(start);
    return 0;
}