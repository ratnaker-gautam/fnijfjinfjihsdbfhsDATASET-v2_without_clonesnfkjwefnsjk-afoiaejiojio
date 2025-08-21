//Falcon-180B DATASET v1.0 Category: Procedurally Generated Maze ; Style: all-encompassing
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#define WIDTH 50
#define HEIGHT 50

int maze[HEIGHT][WIDTH];
int start_x, start_y;
int end_x, end_y;

void create_maze(int x, int y) {
    int dir = rand() % 4;
    switch (dir) {
        case 0:
            if (y > 0 && maze[y - 1][x]!= 1) {
                maze[y - 1][x] = 1;
                create_maze(x, y - 1);
            }
            break;
        case 1:
            if (y < HEIGHT - 1 && maze[y + 1][x]!= 1) {
                maze[y + 1][x] = 1;
                create_maze(x, y + 1);
            }
            break;
        case 2:
            if (x > 0 && maze[y][x - 1]!= 1) {
                maze[y][x - 1] = 1;
                create_maze(x - 1, y);
            }
            break;
        case 3:
            if (x < WIDTH - 1 && maze[y][x + 1]!= 1) {
                maze[y][x + 1] = 1;
                create_maze(x + 1, y);
            }
            break;
    }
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

int main() {
    srand(time(NULL));
    create_maze(0, 0);
    start_x = rand() % WIDTH;
    start_y = rand() % HEIGHT;
    end_x = rand() % WIDTH;
    end_y = rand() % HEIGHT;
    maze[start_y][start_x] = 2;
    maze[end_y][end_x] = 3;
    print_maze();
    return 0;
}