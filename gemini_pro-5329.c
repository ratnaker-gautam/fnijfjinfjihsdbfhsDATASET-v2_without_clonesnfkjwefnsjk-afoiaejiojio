//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 50
#define HEIGHT 50

int maze[HEIGHT][WIDTH];

void generateMaze(int x, int y) {
    maze[x][y] = 1;

    int directions[] = {0, 1, 2, 3};
    for (int i = 0; i < 4; i++) {
        int direction = directions[i];
        int newX = x;
        int newY = y;
        switch (direction) {
            case 0:
                newX--;
                break;
            case 1:
                newY++;
                break;
            case 2:
                newX++;
                break;
            case 3:
                newY--;
                break;
        }
        if (newX >= 0 && newX < WIDTH && newY >= 0 && newY < HEIGHT && maze[newX][newY] == 0) {
            generateMaze(newX, newY);
        }
    }
}

void printMaze() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (maze[i][j] == 0) {
                printf(" ");
            } else {
                printf("#");
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    generateMaze(0, 0);
    printMaze();
    return 0;
}