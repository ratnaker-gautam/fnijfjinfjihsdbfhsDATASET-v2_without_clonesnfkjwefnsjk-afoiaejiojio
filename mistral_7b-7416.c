//MISTRAL-7B DATASET v1.0 Category: Procedurally Generated Maze ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 21
#define HEIGHT 21
#define WALL 0
#define PATH 1

typedef struct {
    int x, y;
} point;

int maze[WIDTH][HEIGHT];
point stack[WIDTH * HEIGHT / 2];
int top = 0;

void randomize() {
    int i, j;
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            maze[i][j] = WALL;
        }
    }
    maze[WIDTH / 2][HEIGHT / 2] = PATH;
    stack[top++] = (point){WIDTH / 2, HEIGHT / 2};
}

void generate_maze(int x, int y) {
    point current = (point){x, y};
    int dx[4] = {-1, 0, 1, 0};
    int dy[4] = {0, 1, 0, -1};

    while (top > 0) {
        point next = stack[--top];
        int nx = next.x, ny = next.y;

        int index = (nx + ny * WIDTH) % (WIDTH * HEIGHT);

        for (int i = 0; i < 4; i++) {
            int nx2 = nx + dx[i], ny2 = ny + dy[i];

            if (nx2 >= 0 && nx2 < WIDTH && ny2 >= 0 && ny2 < HEIGHT && maze[nx2][ny2] == WALL) {
                maze[nx2][ny2] = PATH;
                maze[nx + dx[i]][ny + dy[i]] = PATH;

                stack[top++] = (point){nx2, ny2};
                current = (point){nx2, ny2};
                break;
            }
        }
    }
}

void print_maze() {
    int i, j;
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            printf("%d", maze[i][j]);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    randomize();
    generate_maze(0, 0);
    print_maze();
    return 0;
}