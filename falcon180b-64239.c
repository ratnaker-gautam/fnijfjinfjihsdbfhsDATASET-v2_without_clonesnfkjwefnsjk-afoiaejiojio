//Falcon-180B DATASET v1.0 Category: Procedurally Generated Maze ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 25
#define HEIGHT 25

int maze[HEIGHT][WIDTH];
int start_x, start_y, end_x, end_y;

void init_maze() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            maze[i][j] = 1;
        }
    }
    start_x = rand() % HEIGHT;
    start_y = rand() % WIDTH;
    end_x = rand() % HEIGHT;
    end_y = rand() % WIDTH;
    maze[start_x][start_y] = 0;
    maze[end_x][end_y] = 0;
}

void print_maze() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (maze[i][j] == 1) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int is_valid_move(int x, int y, int dx, int dy) {
    if (x + dx < 0 || x + dx >= WIDTH || y + dy < 0 || y + dy >= HEIGHT) {
        return 0;
    }
    if (maze[y + dy][x + dx] == 1) {
        return 0;
    }
    return 1;
}

void generate_maze() {
    srand(time(NULL));
    init_maze();
    int x = start_x;
    int y = start_y;
    while (1) {
        int dx = rand() % 3 - 1;
        int dy = rand() % 3 - 1;
        if (is_valid_move(x, y, dx, dy)) {
            maze[y + dy][x + dx] = 0;
            x += dx;
            y += dy;
        } else {
            break;
        }
    }
}

int main() {
    generate_maze();
    print_maze();
    return 0;
}