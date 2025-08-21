//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 20

typedef struct {
    int x;
    int y;
} Point;

typedef enum {
    WALL,
    PATH,
    START,
    END
} CellType;

CellType maze[HEIGHT][WIDTH];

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

void carvePath(int x, int y) {
    int directions[4][2] = { {2, 0}, {-2, 0}, {0, 2}, {0, -2} };
    for (int i = 0; i < 4; i++) {
        int randDir = rand() % 4;
        int tmpX = directions[i][0];
        int tmpY = directions[i][1];
        directions[i][0] = directions[randDir][0];
        directions[i][1] = directions[randDir][1];
        directions[randDir][0] = tmpX;
        directions[randDir][1] = tmpY;
    }

    for (int i = 0; i < 4; i++) {
        int newX = x + directions[i][0];
        int newY = y + directions[i][1];

        if (newX > 0 && newX < WIDTH && newY > 0 && newY < HEIGHT && maze[newY][newX] == PATH) {
            maze[y + directions[i][1] / 2][x + directions[i][0] / 2] = PATH;
            carvePath(newX, newY);
        }
    }
}

void generateMaze() {
    srand(time(NULL));
    initializeMaze();
    maze[1][1] = START; // Starting point
    carvePath(1, 1);
    maze[HEIGHT - 2][WIDTH - 2] = END; // Ending point
}

void printMaze() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (maze[y][x] == WALL) {
                printf("█");
            } else if (maze[y][x] == PATH) {
                printf("  ");
            } else if (maze[y][x] == START) {
                printf("S ");
            } else if (maze[y][x] == END) {
                printf("E ");
            }
        }
        printf("\n");
    }
}

int main() {
    generateMaze();
    printMaze();
    return 0;
}