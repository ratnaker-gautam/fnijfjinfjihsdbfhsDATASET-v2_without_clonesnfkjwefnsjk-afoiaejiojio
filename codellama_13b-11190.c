//Code Llama-13B DATASET v1.0 Category: Procedurally Generated Maze ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 10
#define HEIGHT 10

#define MAZE_SIZE (WIDTH * HEIGHT)
#define MAX_DISTANCE 100

typedef struct {
    int x;
    int y;
} point_t;

int maze[MAZE_SIZE];
int visited[MAZE_SIZE];

void generate_maze(int x, int y) {
    if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT) {
        return;
    }

    if (visited[x + y * WIDTH]) {
        return;
    }

    visited[x + y * WIDTH] = 1;

    int distance = rand() % MAX_DISTANCE;
    if (distance < 20) {
        maze[x + y * WIDTH] = 1;
    } else {
        maze[x + y * WIDTH] = 0;
    }

    int next_x = x + (rand() % 3) - 1;
    int next_y = y + (rand() % 3) - 1;

    generate_maze(next_x, next_y);
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < MAZE_SIZE; i++) {
        maze[i] = 0;
        visited[i] = 0;
    }

    generate_maze(0, 0);

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (maze[i * WIDTH + j]) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }

    return 0;
}