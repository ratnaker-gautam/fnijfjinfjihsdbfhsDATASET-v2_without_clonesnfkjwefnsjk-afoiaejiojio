//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 21
#define HEIGHT 21

typedef struct {
    int x;
    int y;
} Point;

int maze[HEIGHT][WIDTH];

void generateMaze() {
    srand(time(NULL));

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            maze[i][j] = 1;
        }
    }

    Point stack[WIDTH * HEIGHT];
    int top = 0;

    Point start = { rand() % WIDTH, rand() % HEIGHT };
    stack[top++] = start;
    maze[start.y][start.x] = 0;

    while (top > 0) {
        Point current = stack[--top];

        int directions[4] = { 0, 1, 2, 3 };

        for (int i = 0; i < 4; i++) {
            int index = rand() % 4;
            int temp = directions[i];
            directions[i] = directions[index];
            directions[index] = temp;
        }

        for (int i = 0; i < 4; i++) {
            int dx = 0;
            int dy = 0;

            switch (directions[i]) {
                case 0:
                    dx = -1;
                    break;
                case 1:
                    dy = -1;
                    break;
                case 2:
                    dx = 1;
                    break;
                case 3:
                    dy = 1;
                    break;
            }

            Point next = { current.x + dx, current.y + dy };

            if (next.x >= 0 && next.x < WIDTH && next.y >= 0 && next.y < HEIGHT && maze[next.y][next.x] == 1) {
                stack[top++] = next;
                maze[next.y][next.x] = 0;
            }
        }
    }
}

void printMaze() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", maze[i][j] == 1 ? '#' : ' ');
        }
        printf("\n");
    }
}

int main() {
    generateMaze();
    printMaze();
    return 0;
}