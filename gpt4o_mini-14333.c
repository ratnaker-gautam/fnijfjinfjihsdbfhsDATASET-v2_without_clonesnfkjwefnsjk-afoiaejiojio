//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 21
#define HEIGHT 21
#define EMPTY ' '
#define WALL '#'

char maze[HEIGHT][WIDTH];

void initializeMaze() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x % 2 == 0 || y % 2 == 0) {
                maze[y][x] = WALL;
            } else {
                maze[y][x] = EMPTY;
            }
        }
    }
}

void carvePath(int x, int y) {
    int directions[4][2] = {
        {2, 0},    // down
        {-2, 0},   // up
        {0, 2},    // right
        {0, -2}    // left
    };
    
    // Shuffle directions for randomness
    for (int i = 0; i < 4; i++) {
        int j = rand() % 4;
        int temp[2] = {directions[i][0], directions[i][1]};
        directions[i][0] = directions[j][0];
        directions[i][1] = directions[j][1];
        directions[j][0] = temp[0];
        directions[j][1] = temp[1];
    }
    
    for (int i = 0; i < 4; i++) {
        int newX = x + directions[i][0];
        int newY = y + directions[i][1];

        if (newX > 0 && newX < WIDTH - 1 && newY > 0 && newY < HEIGHT - 1 && maze[newY][newX] == EMPTY) {
            maze[newY][newX] = EMPTY;
            maze[y + directions[i][1] / 2][x + directions[i][0] / 2] = EMPTY;
            carvePath(newX, newY);
        }
    }
}

void generateMaze() {
    srand(time(NULL));
    initializeMaze();
    carvePath(1, 1);
}

void printMaze() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            printf("%c", maze[y][x]);
        }
        printf("\n");
    }
}

int main() {
    printf("Maze Generation Initiated...\n");
    generateMaze();
    printf("Maze Generation Complete:\n");
    printMaze();
    return 0;
}