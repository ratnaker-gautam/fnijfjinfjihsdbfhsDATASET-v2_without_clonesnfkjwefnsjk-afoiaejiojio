//Falcon-180B DATASET v1.0 Category: Maze Route Finder ; Style: romantic
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 101
#define HEIGHT 101

int maze[HEIGHT][WIDTH];

void init_maze() {
    int i, j;
    for (i = 0; i < HEIGHT; ++i) {
        for (j = 0; j < WIDTH; ++j) {
            maze[i][j] = 1;
        }
    }
    maze[0][0] = 0;
    maze[0][WIDTH - 1] = 0;
    maze[HEIGHT - 1][0] = 0;
    maze[HEIGHT - 1][WIDTH - 1] = 0;
}

void print_maze(int x, int y) {
    int i, j;
    for (i = 0; i < HEIGHT; ++i) {
        for (j = 0; j < WIDTH; ++j) {
            if (maze[i][j] == 0) {
                printf("  ");
            } else {
                printf("# ");
            }
        }
        printf("\n");
    }
    printf("You are at (%d,%d)\n", x, y);
}

void move(int *x, int *y, int dx, int dy) {
    if (maze[*x][*y + dx] == 0) {
        *x += dx;
        *y += dy;
    }
}

int main() {
    int x = 0, y = 0;
    init_maze();
    print_maze(x, y);

    while (1) {
        char key;
        printf("Press 'w' to move up,'s' to move down, 'a' to move left, 'd' to move right, 'q' to quit: ");
        scanf("%c", &key);
        if (key == 'q') {
            break;
        }
        switch (key) {
            case 'w':
                move(&x, &y, 0, -1);
                break;
            case's':
                move(&x, &y, 0, 1);
                break;
            case 'a':
                move(&x, &y, -1, 0);
                break;
            case 'd':
                move(&x, &y, 1, 0);
                break;
            default:
                printf("Invalid key!\n");
        }
        print_maze(x, y);
    }

    return 0;
}