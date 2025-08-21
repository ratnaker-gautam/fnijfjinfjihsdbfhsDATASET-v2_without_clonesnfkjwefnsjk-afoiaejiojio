//GEMINI-pro DATASET v1.0 Category: Maze Route Finder ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

int maze[HEIGHT][WIDTH];

void generateMaze() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            maze[i][j] = rand() % 2;
        }
    }
}

void printMaze() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", maze[i][j] ? '#' : ' ');
        }
        printf("\n");
    }
}

int findPath(int x, int y) {
    if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT) {
        return 0;
    }
    if (maze[y][x] == 1) {
        return 0;
    }
    if (x == WIDTH - 1 && y == HEIGHT - 1) {
        return 1;
    }
    return findPath(x + 1, y) || findPath(x - 1, y) || findPath(x, y + 1) || findPath(x, y - 1);
}

int main() {
    srand(time(NULL));
    generateMaze();
    printMaze();
    if (findPath(0, 0)) {
        printf("There is a path through the maze!\n");
    } else {
        printf("There is no path through the maze!\n");
    }
    return 0;
}