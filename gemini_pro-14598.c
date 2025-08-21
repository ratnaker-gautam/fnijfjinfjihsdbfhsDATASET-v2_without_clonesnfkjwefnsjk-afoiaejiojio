//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define WIDTH 50
#define HEIGHT 30

typedef struct cell {
    int x, y;
    int walls[4]; // 0: north, 1: east, 2: south, 3: west
} cell;

cell maze[WIDTH][HEIGHT];

void initMaze() {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            maze[i][j].x = i;
            maze[i][j].y = j;
            for (int k = 0; k < 4; k++) {
                maze[i][j].walls[k] = 1;
            }
        }
    }
}

void printMaze() {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            if (maze[i][j].walls[0]) {
                printf("+--");
            } else {
                printf("+  ");
            }
        }
        printf("+\n");

        for (int j = 0; j < HEIGHT; j++) {
            if (maze[i][j].walls[3]) {
                printf("|  ");
            } else {
                printf("   ");
            }
        }
        printf("|\n");
    }

    for (int j = 0; j < HEIGHT; j++) {
        printf("+--");
    }
    printf("+\n");
}

void generateMaze() {
    srand(time(NULL));

    int stack[WIDTH * HEIGHT];
    int top = 0;

    int currentX = 0;
    int currentY = 0;

    while (top > 0 || currentX != WIDTH - 1 || currentY != HEIGHT - 1) {
        int neighbors[4];
        int numNeighbors = 0;

        if (currentX > 0 && maze[currentX - 1][currentY].walls[1] == 1) {
            neighbors[numNeighbors++] = 0;
        }
        if (currentY > 0 && maze[currentX][currentY - 1].walls[2] == 1) {
            neighbors[numNeighbors++] = 1;
        }
        if (currentX < WIDTH - 1 && maze[currentX + 1][currentY].walls[3] == 1) {
            neighbors[numNeighbors++] = 2;
        }
        if (currentY < HEIGHT - 1 && maze[currentX][currentY + 1].walls[0] == 1) {
            neighbors[numNeighbors++] = 3;
        }

        if (numNeighbors > 0) {
            int next = neighbors[rand() % numNeighbors];

            switch (next) {
                case 0:
                    maze[currentX][currentY].walls[3] = 0;
                    maze[currentX - 1][currentY].walls[1] = 0;
                    currentX--;
                    break;
                case 1:
                    maze[currentX][currentY].walls[0] = 0;
                    maze[currentX][currentY - 1].walls[2] = 0;
                    currentY--;
                    break;
                case 2:
                    maze[currentX][currentY].walls[1] = 0;
                    maze[currentX + 1][currentY].walls[3] = 0;
                    currentX++;
                    break;
                case 3:
                    maze[currentX][currentY].walls[2] = 0;
                    maze[currentX][currentY + 1].walls[0] = 0;
                    currentY++;
                    break;
            }

            stack[top++] = currentX;
            stack[top++] = currentY;
        } else {
            currentX = stack[--top];
            currentY = stack[--top];
        }
    }
}

int main() {
    initMaze();
    generateMaze();
    printMaze();

    return 0;
}