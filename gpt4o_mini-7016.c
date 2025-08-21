//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 21
#define HEIGHT 21

typedef struct {
    int x, y;
} Position;

char maze[HEIGHT][WIDTH];

void initializeMaze() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x % 2 == 0 || y % 2 == 0) {
                maze[y][x] = '#'; // Wall
            } else {
                maze[y][x] = ' '; // Empty space
            }
        }
    }
}

void carvePath(Position pos) {
    // Array to randomly shuffle directions
    Position directions[4] = {{0, 1}, {1, 0}, {0, -1}, {-1, 0}};
    for (int i = 0; i < 4; i++) {
        int j = rand() % 4;
        Position temp = directions[i];
        directions[i] = directions[j];
        directions[j] = temp;
    }

    for (int i = 0; i < 4; i++) {
        Position dir = directions[i];
        int nx = pos.x + dir.x * 2;
        int ny = pos.y + dir.y * 2;

        if (nx > 0 && nx < WIDTH - 1 && ny > 0 && ny < HEIGHT - 1 && maze[ny][nx] == ' ') {
            maze[pos.y + dir.y][pos.x + dir.x] = ' '; // Remove wall
            maze[ny][nx] = ' '; // Create new path
            carvePath((Position){nx, ny});
        }
    }
}

void generateMaze() {
    srand(time(NULL));
    Position start = {1, 1};
    maze[start.y][start.x] = ' '; // Start point
    carvePath(start);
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
    printf("Procedurally Generated Maze:\n");
    initializeMaze();
    generateMaze();
    printMaze();
    
    return 0;
}