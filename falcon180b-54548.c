//Falcon-180B DATASET v1.0 Category: Procedurally Generated Maze ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 50
#define HEIGHT 50

int maze[HEIGHT][WIDTH];

void init_maze() {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            maze[i][j] = 1;
        }
    }
}

void print_maze() {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            if (maze[i][j] == 1) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void generate_maze() {
    int x, y, dir;
    srand(time(NULL));
    dir = rand() % 4;
    x = rand() % HEIGHT;
    y = rand() % WIDTH;
    maze[x][y] = 0;
    while (1) {
        int nx, ny;
        switch (dir) {
            case 0:
                ny = x - 1;
                break;
            case 1:
                nx = x + 1;
                break;
            case 2:
                ny = y + 1;
                break;
            case 3:
                nx = y - 1;
                break;
        }
        if (nx >= 0 && nx < HEIGHT && ny >= 0 && ny < WIDTH && maze[nx][ny] == 1) {
            maze[x][y] |= (1 << dir);
            x = nx;
            y = ny;
        } else {
            dir = (dir + 1) % 4;
            if (dir == 0) {
                x--;
            } else if (dir == 1) {
                x++;
            } else if (dir == 2) {
                y++;
            } else {
                y--;
            }
        }
        if (dir == 0 && x == 0 || dir == 1 && x == HEIGHT - 1 || dir == 2 && y == 0 || dir == 3 && y == WIDTH - 1) {
            break;
        }
    }
}

int main() {
    int i, j;
    init_maze();
    generate_maze();
    print_maze();
    return 0;
}