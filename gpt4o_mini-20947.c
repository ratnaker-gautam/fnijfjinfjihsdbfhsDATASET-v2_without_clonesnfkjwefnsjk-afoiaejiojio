//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10

char maze[HEIGHT][WIDTH];
int visited[HEIGHT][WIDTH];

void initializeMaze() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x % 2 == 0 || y % 2 == 0) {
                maze[y][x] = '#'; // walls
            } else {
                maze[y][x] = ' '; // paths
            }
            visited[y][x] = 0; // marking all cells unvisited
        }
    }
}

void carvePath(int x, int y) {
    int directions[4][2] = {{-2, 0}, {2, 0}, {0, -2}, {0, 2}};
    visited[y][x] = 1; // mark as visited

    // Shuffle directions to create a random maze
    for (int i = 0; i < 4; i++) {
        int j = rand() % (4 - i) + i; // random index
        int tempX = directions[i][0];
        int tempY = directions[i][1];
        directions[i][0] = directions[j][0];
        directions[i][1] = directions[j][1];
        directions[j][0] = tempX;
        directions[j][1] = tempY;
    }

    // Explore each direction
    for (int i = 0; i < 4; i++) {
        int nx = x + directions[i][0];
        int ny = y + directions[i][1];

        if (ny > 0 && ny < HEIGHT && nx > 0 && nx < WIDTH && !visited[ny][nx]) {
            maze[y + (ny - y) / 2][x + (nx - x) / 2] = ' '; // remove wall
            carvePath(nx, ny); // recurse
        }
    }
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
    srand(time(NULL)); // seed for random number generation

    initializeMaze();
    carvePath(1, 1); // starting from (1, 1)

    printf("Generated Maze:\n");
    printMaze();
    
    return 0;
}