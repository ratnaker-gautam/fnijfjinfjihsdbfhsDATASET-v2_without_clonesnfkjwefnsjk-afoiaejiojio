//Code Llama-13B DATASET v1.0 Category: Procedurally Generated Maze ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAP_WIDTH 10
#define MAP_HEIGHT 10

int maze[MAP_HEIGHT][MAP_WIDTH];
int visited[MAP_HEIGHT][MAP_WIDTH];

void generateMaze() {
    srand(time(NULL));

    for (int i = 0; i < MAP_HEIGHT; i++) {
        for (int j = 0; j < MAP_WIDTH; j++) {
            maze[i][j] = 1;
            visited[i][j] = 0;
        }
    }

    int currentX = rand() % MAP_WIDTH;
    int currentY = rand() % MAP_HEIGHT;

    while (currentX != 0 || currentY != 0) {
        int neighborX = rand() % MAP_WIDTH;
        int neighborY = rand() % MAP_HEIGHT;

        if (maze[neighborY][neighborX] == 1 && visited[neighborY][neighborX] == 0) {
            maze[neighborY][neighborX] = 0;
            visited[neighborY][neighborX] = 1;
            currentX = neighborX;
            currentY = neighborY;
        }
    }

    for (int i = 0; i < MAP_HEIGHT; i++) {
        for (int j = 0; j < MAP_WIDTH; j++) {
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
    generateMaze();
    return 0;
}