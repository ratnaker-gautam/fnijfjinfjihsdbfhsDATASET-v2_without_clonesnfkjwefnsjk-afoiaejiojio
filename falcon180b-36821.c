//Falcon-180B DATASET v1.0 Category: Pathfinding algorithms ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 10
#define WIDTH 10
#define WALL '#'
#define PATH '.'
#define START 'S'
#define END 'E'
#define MAX_ITERATIONS 1000

char maze[HEIGHT][WIDTH];
int start_x, start_y, end_x, end_y;

void generate_maze(void) {
    int x, y;
    for (y = 0; y < HEIGHT; y++) {
        for (x = 0; x < WIDTH; x++) {
            maze[y][x] = WALL;
        }
    }

    start_x = rand() % HEIGHT;
    start_y = rand() % WIDTH;
    end_x = rand() % HEIGHT;
    end_y = rand() % WIDTH;

    maze[start_y][start_x] = START;
    maze[end_y][end_x] = END;

    int count = 0;
    while (count < MAX_ITERATIONS) {
        int dx = rand() % 3 - 1;
        int dy = rand() % 3 - 1;

        int new_x = start_x + dx;
        int new_y = start_y + dy;

        if (new_x >= 0 && new_x < HEIGHT && new_y >= 0 && new_y < WIDTH && maze[new_y][new_x] == WALL) {
            maze[new_y][new_x] = PATH;
            maze[start_y][start_x] = PATH;
            start_x = new_x;
            start_y = new_y;
            count++;
        }
    }
}

void print_maze(void) {
    int x, y;
    for (y = 0; y < HEIGHT; y++) {
        for (x = 0; x < WIDTH; x++) {
            printf("%c", maze[y][x]);
        }
        printf("\n");
    }
}

int main(void) {
    srand(time(NULL));

    generate_maze();
    print_maze();

    return 0;
}