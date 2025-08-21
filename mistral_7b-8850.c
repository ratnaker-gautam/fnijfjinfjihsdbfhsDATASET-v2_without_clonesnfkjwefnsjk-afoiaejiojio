//MISTRAL-7B DATASET v1.0 Category: Procedurally Generated Maze ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 41
#define HEIGHT 21
#define WALL '#'
#define PATH ' '
#define START 'S'

typedef struct {
    int x, y;
} point;

void print_maze(char maze[HEIGHT][WIDTH]) {
    int i, j;

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            putchar(maze[i][j]);
        }
        putchar('\n');
    }
}

void recursive_backtracking_maze_generator(char maze[HEIGHT][WIDTH], int x, int y) {
    point stack[WIDTH * HEIGHT / 2];
    int top = 0;

    maze[x][y] = PATH;
    stack[top++] = (point){x, y};

    while (top > 0) {
        int dx[4] = {-2, 2, 2, -2};
        int dy[4] = {-2, -2, 2, 2};
        int rand_dir = rand() % 4;

        int nx = x + dx[rand_dir];
        int ny = y + dy[rand_dir];

        if (nx >= 0 && nx < HEIGHT && ny >= 0 && ny < WIDTH && maze[nx][ny] == WALL) {
            maze[nx][ny] = PATH;
            stack[top++] = (point){nx, ny};

            recursive_backtracking_maze_generator(maze, nx, ny);
        } else {
            if (--top < 0) {
                fprintf(stderr, "Error: stack underflow\n");
                exit(1);
            }

            maze[x + dx[rand_dir / 2]][y + dy[rand_dir / 2]] = PATH;
            x += dx[rand_dir / 2];
            y += dy[rand_dir / 2];
        }
    }
}

int main() {
    srand(time(NULL));

    char maze[HEIGHT][WIDTH];
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            maze[i][j] = WALL;
        }
    }

    recursive_backtracking_maze_generator(maze, 1, 1);
    maze[1][1] = START;

    print_maze(maze);

    return 0;
}