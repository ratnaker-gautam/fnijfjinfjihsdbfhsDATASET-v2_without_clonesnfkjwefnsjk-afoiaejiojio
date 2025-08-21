//Falcon-180B DATASET v1.0 Category: Maze Route Finder ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <pthread.h>

#define WIDTH 50
#define HEIGHT 50
#define NUM_THREADS 4

char maze[HEIGHT][WIDTH];

void init_maze() {
    int i, j;
    for (i = 0; i < HEIGHT; ++i) {
        for (j = 0; j < WIDTH; ++j) {
            maze[i][j] = rand() % 2? '.' : '#';
        }
    }
}

void print_maze() {
    int i, j;
    for (i = 0; i < HEIGHT; ++i) {
        for (j = 0; j < WIDTH; ++j) {
            printf("%c", maze[i][j]);
        }
        printf("\n");
    }
}

void *solve_maze(void *param) {
    int x = *(int *)param;
    int y = *(int *)param + 1;
    int i, j;
    int count = 0;
    for (i = -1; i <= 1; ++i) {
        for (j = -1; j <= 1; ++j) {
            if (i == 0 && j == 0)
                continue;
            int nx = x + i;
            int ny = y + j;
            if (nx >= 0 && nx < HEIGHT && ny >= 0 && ny < WIDTH && maze[ny][nx] == '.') {
                count++;
            }
        }
    }
    if (count == 1) {
        maze[y][x] = '*';
    }
}

int main() {
    srand(time(NULL));
    init_maze();
    print_maze();
    pthread_t threads[NUM_THREADS];
    int x, y;
    for (y = 0; y < HEIGHT; y += 2) {
        for (x = 0; x < WIDTH; x += 2) {
            if (maze[y][x] == '.') {
                int *param = malloc(sizeof(int) * 2);
                param[0] = x;
                param[1] = y;
                pthread_create(&threads[0], NULL, solve_maze, param);
            }
        }
    }
    for (int i = 0; i < NUM_THREADS; ++i) {
        pthread_join(threads[i], NULL);
    }
    print_maze();
    return 0;
}