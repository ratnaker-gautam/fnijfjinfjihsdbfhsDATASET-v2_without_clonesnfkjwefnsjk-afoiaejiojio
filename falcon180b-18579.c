//Falcon-180B DATASET v1.0 Category: Procedurally Generated Maze ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 50
#define HEIGHT 50

int maze[HEIGHT][WIDTH];
int start_x, start_y, end_x, end_y;

void generate_maze() {
    int x, y;
    for (y = 0; y < HEIGHT; y++) {
        for (x = 0; x < WIDTH; x++) {
            maze[y][x] = 1;
        }
    }
    start_x = rand() % HEIGHT;
    start_y = rand() % WIDTH;
    end_x = rand() % HEIGHT;
    end_y = rand() % WIDTH;
    maze[start_y][start_x] = 0;
    maze[end_y][end_x] = 0;
    int count = 0;
    while (count < 100) {
        int dx = rand() % 3 - 1;
        int dy = rand() % 3 - 1;
        int nx = start_x + dx;
        int ny = start_y + dy;
        if (nx >= 0 && nx < HEIGHT && ny >= 0 && ny < WIDTH && maze[ny][nx] == 1) {
            maze[ny][nx] = 0;
            count++;
        }
    }
}

void print_maze() {
    int x, y;
    for (y = 0; y < HEIGHT; y++) {
        for (x = 0; x < WIDTH; x++) {
            if (maze[y][x] == 1) {
                printf("X ");
            } else {
                printf("  ");
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    generate_maze();
    print_maze();
    return 0;
}