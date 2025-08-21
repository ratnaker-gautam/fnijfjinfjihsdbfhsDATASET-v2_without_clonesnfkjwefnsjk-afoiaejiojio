//MISTRAL-7B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define WIDTH 21
#define HEIGHT 11
#define VISITED 1
#define WALL 0
#define PATH 2

typedef struct {
    int x, y;
} point;

void maze_generate(int **maze, int x, int y) {
    point stack[WIDTH * HEIGHT / 2];
    int top = 0;
    maze[x][y] = PATH;
    stack[top].x = x;
    stack[top].y = y;
    top++;
    int directions[] = {-2, -2, -2, 0, 0, 2, 2, 2};
    int num_directions = sizeof(directions) / sizeof(directions[0]);

    while (top > 0) {
        int dx = stack[top - 1].x + directions[rand() % num_directions];
        int dy = stack[top - 1].y + directions[rand() % num_directions];

        if (dx >= 0 && dx < WIDTH && dy >= 0 && dy < HEIGHT && maze[dx][dy] == WALL) {
            maze_connect(maze, stack[top - 1].x, stack[top - 1].y, dx, dy);
            maze[dx][dy] = PATH;
            stack[top].x = dx;
            stack[top].y = dy;
            top++;
        } else {
            top--;
        }
    }
}

void maze_connect(int **maze, int x1, int y1, int x2, int y2) {
    if (x1 < x2) {
        int temp = x1;
        x1 = x2;
        x2 = temp;
    }
    if (y1 > y2) {
        int temp = y1;
        y1 = y2;
        y2 = temp;
    }
    for (int i = x1 + 1; i < x2; i++) {
        maze[i][y1] = PATH;
    }
}

void print_maze(int **maze) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf(maze[j][i] == WALL ? "#" : " ");
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    int **maze = malloc(WIDTH * sizeof(int *));
    for (int i = 0; i < WIDTH; i++) {
        maze[i] = calloc(HEIGHT, sizeof(int));
    }

    maze_generate(maze, rand() % WIDTH, rand() % HEIGHT);
    print_maze(maze);

    for (int i = 0; i < WIDTH; i++) {
        free(maze[i]);
    }
    free(maze);

    return 0;
}