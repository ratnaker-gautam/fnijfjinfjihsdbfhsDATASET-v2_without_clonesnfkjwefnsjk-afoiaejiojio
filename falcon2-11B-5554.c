//Falcon2-11B DATASET v1.0 Category: Procedurally Generated Maze ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WALL 0
#define START 1
#define END 2

#define WIDTH 10
#define HEIGHT 10

#define MAX_ITERATIONS 10000

typedef struct {
    int x;
    int y;
} Position;

typedef struct {
    int x;
    int y;
    int direction;
} Direction;

void generateMaze(int maze[HEIGHT][WIDTH], int startX, int startY) {
    srand(time(NULL));

    maze[startY][startX] = START;

    Position current = {startX, startY};
    Position previous = {startX, startY};

    for (int i = 0; i < MAX_ITERATIONS; i++) {
        int x = rand() % (WIDTH - 1);
        int y = rand() % (HEIGHT - 1);

        if (maze[previous.y][previous.x] == WALL && maze[y][x] == 0 && ((previous.x == startX && previous.y == startY) || (previous.x == startX + 1 && previous.y == startY + 1) || (previous.x == startX + 1 && previous.y == startY - 1) || (previous.x == startX - 1 && previous.y == startY - 1))) {
            maze[y][x] = END;
            current.x = x;
            current.y = y;
            break;
        }

        previous = current;
    }
}

int main() {
    int maze[HEIGHT][WIDTH];

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            maze[i][j] = WALL;
        }
    }

    generateMaze(maze, 0, 0);

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (maze[i][j] == END) {
                printf("X\t");
            } else if (maze[i][j] == START) {
                printf("S\t");
            } else {
                printf("#\t");
            }
        }
        printf("\n");
    }

    return 0;
}