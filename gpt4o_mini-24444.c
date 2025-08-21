//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10
#define WALL '#'
#define PATH ' '

typedef struct {
    int x, y;
} Cell;

Cell stack[WIDTH * HEIGHT];
int stackTop = -1;

char maze[HEIGHT][WIDTH];

void initMaze() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            maze[y][x] = WALL;
        }
    }
}

void push(Cell cell) {
    stack[++stackTop] = cell;
}

Cell pop() {
    return stack[stackTop--];
}

int isInBounds(int x, int y) {
    return x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT;
}

void generateMaze(int startX, int startY) {
    push((Cell){startX, startY});
    
    while (stackTop >= 0) {
        Cell current = pop();
        maze[current.y][current.x] = PATH;

        int directions[4][2] = {
            { 0, -1 }, // up
            { 1, 0 },  // right
            { 0, 1 },  // down
            { -1, 0 }  // left
        };

        // Shuffle directions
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
            int newX = current.x + directions[i][0] * 2;
            int newY = current.y + directions[i][1] * 2;

            if (isInBounds(newX, newY) && maze[newY][newX] == WALL) {
                maze[current.y + directions[i][1]][current.x + directions[i][0]] = PATH;
                push((Cell){newX, newY});
            }
        }
    }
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
    srand(time(NULL));
    initMaze();
    generateMaze(1, 1);

    // Ensure the start and end points are paths
    maze[1][0] = PATH; // Start point
    maze[HEIGHT - 2][WIDTH - 1] = PATH; // End point

    printMaze();
    return 0;
}