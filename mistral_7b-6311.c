//MISTRAL-7B DATASET v1.0 Category: Procedurally Generated Maze ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 21
#define HEIGHT 11
#define MID (WIDTH/2)
#define MID_HEIGHT (HEIGHT/2)

int maze[HEIGHT][WIDTH];

void generate_maze(int x, int y) {
    if (maze[y][x] == 0) {
        maze[y][x] = 1;

        for (int dx = -2; dx <= 2; dx += 2) {
            int nx = x + dx;
            int ny = y;
            if (nx >= 0 && nx < WIDTH && ny >= 0 && ny < HEIGHT && maze[ny][nx] == 0) {
                generate_maze(nx, ny);
                maze[y][x] |= (1 << (dx/2));
            }
        }

        for (int dy = -2; dy <= 2; dy += 2) {
            int nx = x;
            int ny = y + dy;
            if (nx >= 0 && nx < WIDTH && ny >= 0 && ny < HEIGHT && maze[ny][nx] == 0) {
                generate_maze(nx, ny);
                maze[y][x] |= (1 << (dy/2));
            }
        }
    }
}

void print_maze() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            printf(maze[y][x] & 1 ? "  ##" : "  . .");
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            maze[y][x] = 0;
        }
    }

    generate_maze(MID, MID_HEIGHT);
    print_maze();

    return 0;
}