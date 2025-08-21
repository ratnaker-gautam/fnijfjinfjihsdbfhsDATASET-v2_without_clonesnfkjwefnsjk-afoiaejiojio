//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>
#include <semaphore.h>

#define HEIGHT 10
#define WIDTH 10
#define NUM_THREADS 4

struct cell {
    int x, y;
    int top;
    int right;
    int bottom;
    int left;
};

struct cell grid[HEIGHT][WIDTH];

sem_t mutex;

void init_grid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j].x = i;
            grid[i][j].y = j;
            grid[i][j].top = -1;
            grid[i][j].right = -1;
            grid[i][j].bottom = -1;
            grid[i][j].left = -1;
        }
    }
}

void create_wall(struct cell *cell, int direction) {
    switch (direction) {
        case 0:
            cell->top = 1;
            break;
        case 1:
            cell->right = 1;
            break;
        case 2:
            cell->bottom = 1;
            break;
        case 3:
            cell->left = 1;
            break;
    }
}

int is_valid(int x, int y) {
    if (x >= 0 && x < HEIGHT && y >= 0 && y < WIDTH) {
        return 1;
    }
    return 0;
}

void percolate(int x, int y) {
    struct cell *cell = &grid[x][y];

    if (cell->top == -1) {
        cell->top = 1;
    }
    if (cell->right == -1) {
        cell->right = 1;
    }
    if (cell->bottom == -1) {
        cell->bottom = 1;
    }
    if (cell->left == -1) {
        cell->left = 1;
    }
}

void *runner(void *param) {
    int id = *(int *) param;
    int x = id / NUM_THREADS;
    int y = id % NUM_THREADS;

    percolate(x, y);

    pthread_exit(0);
}

int main() {
    srand(time(NULL));

    init_grid();

    sem_init(&mutex, 0, 1);

    pthread_t threads[NUM_THREADS * HEIGHT * WIDTH];

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int id = i * WIDTH + j;

            pthread_create(&threads[id], NULL, runner, &id);
        }
    }

    for (int i = 0; i < HEIGHT * WIDTH; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}