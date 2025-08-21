//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10

#define WALL '#'
#define PATH ' '

char maze[HEIGHT][WIDTH];

void init_maze() {
    for(int y = 0; y < HEIGHT; y++) {
        for(int x = 0; x < WIDTH; x++) {
            if (x % 2 == 0 || y % 2 == 0) {
                maze[y][x] = WALL;
            } else {
                maze[y][x] = PATH;
            }
        }
    }
}

void carve_passages(int x, int y) {
    int dx[4] = {2, -2, 0, 0};
    int dy[4] = {0, 0, 2, -2};
    
    // Randomize direction order
    for (int i = 0; i < 4; i++) {
        int r = rand() % 4;
        int temp = dx[i];
        dx[i] = dx[r];
        dx[r] = temp;
        temp = dy[i];
        dy[i] = dy[r];
        dy[r] = temp;
    }

    for (int i = 0; i < 4; i++) {
        int nx = x + dx[i];
        int ny = y + dy[i];

        if (nx > 0 && ny > 0 && nx < WIDTH && ny < HEIGHT && maze[ny][nx] == PATH) {
            maze[y + (ny - y) / 2][x + (nx - x) / 2] = PATH;
            carve_passages(nx, ny);
        }
    }
}

void print_maze() {
    for(int y = 0; y < HEIGHT; y++) {
        for(int x = 0; x < WIDTH; x++) {
            printf("%c", maze[y][x]);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    init_maze();
    carve_passages(1, 1);
    print_maze();
    return 0;
}