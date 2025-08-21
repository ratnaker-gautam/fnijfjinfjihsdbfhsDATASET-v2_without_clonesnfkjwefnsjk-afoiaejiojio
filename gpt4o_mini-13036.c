//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 21
#define HEIGHT 21
#define WALL 'X'
#define PATH ' '

typedef struct {
    int x, y;
} Position;

char maze[HEIGHT][WIDTH];
Position stack[HEIGHT * WIDTH];
int stackPtr = 0;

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

void push(Position pos) {
    stack[stackPtr++] = pos;
}

Position pop() {
    return stack[--stackPtr];
}

int isInside(int x, int y) {
    return x > 0 && y > 0 && x < WIDTH && y < HEIGHT;
}

void generateMaze(int startX, int startY) {
    Position current = {startX, startY};
    maze[current.y][current.x] = PATH;

    push(current);

    while (stackPtr > 0) {
        current = pop();
        int directions[4][2] = { {0, 2}, {2, 0}, {0, -2}, {-2, 0} };
        int numDirections = 4;

        while (numDirections > 0) {
            int randDir = rand() % numDirections;
            int nextX = current.x + directions[randDir][0];
            int nextY = current.y + directions[randDir][1];

            if (isInside(nextX, nextY) && maze[nextY][nextX] == PATH) {
                maze[current.y + (nextY - current.y) / 2][current.x + (nextX - current.x) / 2] = PATH;
                maze[nextY][nextX] = PATH;

                push(current);
                current.x = nextX;
                current.y = nextY;

                numDirections = 4; // Reset because we just made a move
            } else {
                directions[randDir][0] = directions[numDirections - 1][0];
                directions[randDir][1] = directions[numDirections - 1][1];
                numDirections--;
            }
        }
        push(current);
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
    srand(time(NULL));
    initializeMaze();
    generateMaze(1, 1);
    printMaze();
    return 0;
}