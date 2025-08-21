//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 21
#define HEIGHT 21
#define WALL '#'
#define PATH ' '

typedef struct {
    int x, y;
} Point;

char maze[HEIGHT][WIDTH];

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

void carveMaze(int x, int y) {
    int directions[4][2] = {{2, 0}, {-2, 0}, {0, 2}, {0, -2}};
    shuffleDirections(directions);
    
    for (int i = 0; i < 4; i++) {
        int dx = directions[i][0];
        int dy = directions[i][1];
        int newX = x + dx;
        int newY = y + dy;

        if (newX > 0 && newX < WIDTH && newY > 0 && newY < HEIGHT && maze[newY][newX] == PATH) {
            maze[y + dy / 2][x + dx / 2] = PATH; // Carve through wall
            carveMaze(newX, newY); // Recursively carve
        }
    }
}

void shuffleDirections(int directions[4][2]) {
    for (int i = 0; i < 4; i++) {
        int j = rand() % (4 - i) + i;
        int tempX = directions[i][0];
        int tempY = directions[i][1];
        directions[i][0] = directions[j][0];
        directions[i][1] = directions[j][1];
        directions[j][0] = tempX;
        directions[j][1] = tempY;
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
    srand(time(NULL)); // Seed for random number generation

    initializeMaze();
    carveMaze(1, 1); // Start carving from (1,1)

    printMaze(); // Print the generated maze
    return 0;
}