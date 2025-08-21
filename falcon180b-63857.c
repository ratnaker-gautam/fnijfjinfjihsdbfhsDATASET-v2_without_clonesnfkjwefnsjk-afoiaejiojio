//Falcon-180B DATASET v1.0 Category: Maze Route Finder ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 21
#define HEIGHT 11
#define START_X 0
#define START_Y 0
#define END_X 20
#define END_Y 10

void draw_maze(char maze[HEIGHT][WIDTH]) {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            if (maze[i][j] == 1) {
                printf("  ");
            } else {
                printf("██");
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    char maze[HEIGHT][WIDTH] = {0};
    int start_x = START_X, start_y = START_Y;
    int end_x = END_X, end_y = END_Y;
    int x = start_x, y = start_y;
    int dx = 0, dy = -1;
    int path[1000];
    int path_length = 0;

    maze[start_y][start_x] = 1;
    maze[end_y][end_x] = 1;

    while (path_length < 10) {
        dx = rand() % 3 - 1;
        dy = rand() % 3 - 1;
        int new_x = x + dx;
        int new_y = y + dy;
        if (new_x >= 0 && new_x < WIDTH && new_y >= 0 && new_y < HEIGHT && maze[new_y][new_x] == 0) {
            maze[new_y][new_x] = 1;
            x = new_x;
            y = new_y;
            path[path_length++] = new_x * HEIGHT + new_y;
        }
    }

    draw_maze(maze);

    printf("Path: ");
    for (int i = 0; i < path_length; i++) {
        int x = path[i] % WIDTH;
        int y = path[i] / WIDTH;
        printf("%d (%d, %d)", i + 1, x, y);
        if (i + 1 < path_length) {
            printf(" -> ");
        }
    }

    return 0;
}