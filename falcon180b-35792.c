//Falcon-180B DATASET v1.0 Category: Procedurally Generated Maze ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 21
#define HEIGHT 11

int maze[HEIGHT][WIDTH];
int start_x, start_y, end_x, end_y;

void generate_maze(int x, int y) {
    int directions[4][2] = {{0, 1}, {0, -1}, {1, 0}, {-1, 0}};
    int count = 0;
    int dx, dy;

    maze[y][x] = 1;

    while (count < 4) {
        dx = rand() % 2 - 1;
        dy = rand() % 2 - 1;

        if (dx == 0 && dy == 0)
            continue;

        int nx = x + dx;
        int ny = y + dy;

        if (nx >= 0 && nx < WIDTH && ny >= 0 && ny < HEIGHT && maze[ny][nx] == 0) {
            maze[ny][nx] = 1;
            generate_maze(nx, ny);
            count++;
        }
    }
}

void print_maze() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (maze[i][j] == 1)
                printf(" ");
            else
                printf("#");
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++)
            maze[i][j] = 0;
    }

    generate_maze(0, rand() % HEIGHT);

    start_x = 0;
    start_y = rand() % HEIGHT;

    while (maze[start_y][start_x] == 1) {
        start_x = rand() % WIDTH;
        start_y = rand() % HEIGHT;
    }

    end_x = WIDTH - 1;
    end_y = rand() % HEIGHT;

    while (maze[end_y][end_x] == 1) {
        end_x = rand() % WIDTH;
        end_y = rand() % HEIGHT;
    }

    maze[start_y][start_x] = 2;
    maze[end_y][end_x] = 3;

    print_maze();

    return 0;
}