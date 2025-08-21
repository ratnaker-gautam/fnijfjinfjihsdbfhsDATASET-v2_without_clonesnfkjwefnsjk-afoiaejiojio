//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 21
#define HEIGHT 21

void initializeMaze(char maze[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x % 2 == 0 || y % 2 == 0) {
                maze[y][x] = '#'; // Wall
            } else {
                maze[y][x] = ' '; // Space
            }
        }
    }
}

void carvePassages(int x, int y, char maze[HEIGHT][WIDTH]) {
    int directions[4][2] = { {2, 0}, {-2, 0}, {0, 2}, {0, -2} };
    // Randomly shuffle directions
    for (int i = 0; i < 4; i++) {
        int j = rand() % 4;
        int tempX = directions[i][0];
        int tempY = directions[i][1];
        directions[i][0] = directions[j][0];
        directions[i][1] = directions[j][1];
        directions[j][0] = tempX;
        directions[j][1] = tempY;
    }

    for (int i = 0; i < 4; i++) {
        int newX = x + directions[i][0];
        int newY = y + directions[i][1];

        if (newX > 0 && newX < WIDTH && newY > 0 && newY < HEIGHT && maze[newY][newX] == ' ') {
            maze[y + directions[i][1] / 2][x + directions[i][0] / 2] = ' '; // Carve passage
            maze[newY][newX] = ' ';
            carvePassages(newX, newY, maze);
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

int main() {
    srand(time(NULL));
    
    char maze[HEIGHT][WIDTH];
    initializeMaze(maze);
    
    carvePassages(1, 1, maze);
    
    printMaze(maze);
    
    return 0;
}