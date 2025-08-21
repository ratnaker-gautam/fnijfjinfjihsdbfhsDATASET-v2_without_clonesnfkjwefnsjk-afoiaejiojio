//MISTRAL-7B DATASET v1.0 Category: Procedurally Generated Maze ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 31
#define HEIGHT 21
#define WALL 0
#define PATH 1

typedef struct {
    int x, y;
} point;

point stack[WIDTH * HEIGHT / 2];
int top = 0;

void print_maze(int maze[WIDTH][HEIGHT]) {
    int x, y;

    for (y = 0; y < HEIGHT; y++) {
        for (x = 0; x < WIDTH; x++) {
            printf(maze[x][y] == WALL ? "##" : "  ");
        }
        printf("\n");
    }
}

void generate_maze(int maze[WIDTH][HEIGHT], int start_x, int start_y) {
    point stack_top;
    int dx[4] = {1, 1, -1, -1}, dy[4] = {1, -1, 1, -1}, count;

    maze[start_x][start_y] = PATH;
    stack[top++] = (point){start_x, start_y};

    while (top) {
        stack_top = stack[--top];

        for (count = 0; count < 4; count++) {
            int new_x = stack_top.x + dx[count],
                new_y = stack_top.y + dy[count];

            if (new_x >= 0 && new_x < WIDTH && new_y >= 0 && new_y < HEIGHT &&
                maze[new_x][new_y] == WALL) {

                maze[stack_top.x][stack_top.y] = PATH;
                maze[new_x][new_y] = PATH;

                stack[top++] = (point){new_x, new_y};
                break;
            }
        }
    }
}

int main() {
    srand(time(NULL));
    int maze[WIDTH][HEIGHT];
    int start_x, start_y;

    for (int i = 0; i < WIDTH; i++)
        for (int j = 0; j < HEIGHT; j++)
            maze[i][j] = WALL;

    do {
        start_x = rand() % WIDTH;
        start_y = rand() % HEIGHT;
    } while (maze[start_x][start_y] == WALL);

    generate_maze(maze, start_x, start_y);
    print_maze(maze);

    return 0;
}