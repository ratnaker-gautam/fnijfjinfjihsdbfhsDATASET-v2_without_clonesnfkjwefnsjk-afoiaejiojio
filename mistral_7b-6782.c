//MISTRAL-7B DATASET v1.0 Category: Procedurally Generated Maze ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 21
#define HEIGHT 11

typedef struct {
    int x, y;
} Point;

void print_maze(int maze[WIDTH][HEIGHT]) {
    int i, j;
    for (i = 0; i < HEIGHT; ++i) {
        for (j = 0; j < WIDTH; ++j) {
            if (maze[j][i] == 0)
                printf("%c", i % 2 == 0 ? ' ' : '-');
            else
                printf("%c", i % 2 == 0 ? '.' : '|');
        }
        printf("\n");
    }
}

void generate_maze(int maze[WIDTH][HEIGHT]) {
    Point stack[WIDTH * HEIGHT / 2];
    int top = 0;
    Point current = {0, 0};
    maze[current.x][current.y] = 1;
    stack[top++] = current;

    while (top > 0) {
        current = stack[--top];
        int dx[4] = {-1, 1, 1, -1};
        int dy[4] = {-1, -1, 1, 1};

        int pass = 0;
        for (int i = 0; i < 4; ++i) {
            int nx = current.x + dx[i];
            int ny = current.y + dy[i];

            if (nx >= 0 && nx < WIDTH && ny >= 0 && ny < HEIGHT && maze[nx][ny] == 0) {
                maze[nx][ny] = 1;
                stack[top++] = (Point){nx, ny};
                pass = 1;
                break;
            }
        }

        if (!pass) {
            int bx = current.x;
            int by = current.y;

            for (int i = 0; i < 4; ++i) {
                int nx = current.x + dx[i];
                int ny = current.y + dy[i];

                if (maze[nx][ny] == 1) {
                    maze[bx + dx[(i + 2) % 4]][by] = 1;
                    current.x = nx;
                    current.y = ny;
                    break;
                }
            }
        }
    }
}

int main() {
    srand(time(NULL));
    int maze[WIDTH][HEIGHT];

    for (int i = 0; i < WIDTH; ++i)
        for (int j = 0; j < HEIGHT; ++j)
            maze[i][j] = 0;

    generate_maze(maze);
    print_maze(maze);

    return 0;
}