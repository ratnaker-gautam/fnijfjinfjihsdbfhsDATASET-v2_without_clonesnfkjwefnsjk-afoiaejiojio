//Falcon-180B DATASET v1.0 Category: Procedurally Generated Maze ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 25
#define HEIGHT 25

int maze[HEIGHT][WIDTH];
int start_x, start_y, end_x, end_y;

void generate_maze() {
    int x, y;

    for (x = 0; x < HEIGHT; x++) {
        for (y = 0; y < WIDTH; y++) {
            maze[x][y] = 1;
        }
    }

    start_x = rand() % HEIGHT;
    start_y = rand() % WIDTH;
    end_x = rand() % HEIGHT;
    end_y = rand() % WIDTH;

    maze[start_x][start_y] = 0;
    maze[end_x][end_y] = 0;

    int directions[4] = {0, 1, 0, -1};
    int num_directions = rand() % 4;

    for (int i = 0; i < num_directions; i++) {
        int dir = directions[i];
        int x = start_x;
        int y = start_y;

        while (x >= 0 && x < HEIGHT && y >= 0 && y < WIDTH && maze[x][y] == 1) {
            maze[x][y] = 0;
            x += dir;
            y += dir;
        }
    }
}

void print_maze() {
    for (int x = 0; x < HEIGHT; x++) {
        for (int y = 0; y < WIDTH; y++) {
            if (maze[x][y] == 1) {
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
    generate_maze();
    print_maze();

    return 0;
}