//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10

typedef enum { WALL, PATH } Cell;

typedef struct {
    Cell cells[HEIGHT][WIDTH];
} Maze;

void initMaze(Maze *maze) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            maze->cells[y][x] = WALL;
        }
    }
}

void carvePath(Maze *maze, int x, int y) {
    maze->cells[y][x] = PATH;

    int directions[4] = { 0, 1, 2, 3 };
    for (int i = 0; i < 4; i++) {
        int r = rand() % 4;
        int temp = directions[i];
        directions[i] = directions[r];
        directions[r] = temp;
    }

    for (int i = 0; i < 4; i++) {
        int dir = directions[i];
        int nx = x, ny = y;

        switch (dir) {
            case 0: nx += 2; break;  // East
            case 1: nx -= 2; break;  // West
            case 2: ny += 2; break;  // South
            case 3: ny -= 2; break;  // North
        }

        if (nx >= 0 && nx < WIDTH && ny >= 0 && ny < HEIGHT && maze->cells[ny][nx] == WALL) {
            maze->cells[ny][nx] = PATH; // Create a path
            maze->cells[y + (ny - y) / 2][x + (nx - x) / 2] = PATH; // Remove wall
            carvePath(maze, nx, ny); // Recur
        }
    }
}

void printMaze(const Maze *maze) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (maze->cells[y][x] == WALL) {
                printf("##");
            } else {
                printf("  ");
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    Maze maze;
    initMaze(&maze);

    int startX = 1, startY = 1;
    carvePath(&maze, startX, startY);

    printMaze(&maze);
    
    return 0;
}