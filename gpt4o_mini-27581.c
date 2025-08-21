//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define WIDTH 21
#define HEIGHT 21

char maze[HEIGHT][WIDTH];
bool visited[HEIGHT][WIDTH];

void initializeMaze() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i % 2 == 1 && j % 2 == 1) {
                maze[i][j] = ' ';
            } else {
                maze[i][j] = '#';
            }
            visited[i][j] = false;
        }
    }
}

void carvePath(int x, int y) {
    // Directions for moving: down, up, right, left
    int directions[4][2] = { {2, 0}, {-2, 0}, {0, 2}, {0, -2} };
    visited[y][x] = true;

    // Shuffle directions to randomize the maze
    for (int i = 0; i < 4; i++) {
        int j = rand() % 4;
        int temp[2] = { directions[i][0], directions[i][1] };
        directions[i][0] = directions[j][0];
        directions[i][1] = directions[j][1];
        directions[j][0] = temp[0];
        directions[j][1] = temp[1];
    }

    for (int i = 0; i < 4; i++) {
        int nx = x + directions[i][1];
        int ny = y + directions[i][0];

        if (ny > 0 && ny < HEIGHT - 1 && nx > 0 && nx < WIDTH - 1 && !visited[ny][nx]) {
            maze[y + (ny - y) / 2][x + (nx - x) / 2] = ' ';
            carvePath(nx, ny);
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
    carvePath(1, 1);  // Start carving the maze from (1,1)
    
    printMaze();
    return 0;
}