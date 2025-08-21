//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define HEIGHT 10
#define WIDTH 10
#define N_THREADS 4

typedef struct {
    int id;
    int x, y;
} Cell;

Cell grid[HEIGHT][WIDTH];

void init_grid() {
    srand(time(NULL));
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j].id = rand() % 2;
        }
    }
}

void print_grid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (grid[i][j].id == 1) {
                printf("#");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

void *percolate(void *param) {
    int x = ((int*)param)[0];
    int y = ((int*)param)[1];

    if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT) {
        return NULL;
    }

    Cell cell = grid[y][x];

    if (cell.id == 1) {
        return NULL;
    }

    int count = 0;
    if (y > 0 && grid[y-1][x].id == 1) {
        count++;
    }
    if (y < HEIGHT-1 && grid[y+1][x].id == 1) {
        count++;
    }
    if (x > 0 && grid[y][x-1].id == 1) {
        count++;
    }
    if (x < WIDTH-1 && grid[y][x+1].id == 1) {
        count++;
    }

    if (count == 3) {
        grid[y][x].id = 1;
    }

    return NULL;
}

int main() {
    pthread_t threads[N_THREADS];
    int x, y;

    init_grid();

    for (int i = 0; i < N_THREADS; i++) {
        x = rand() % WIDTH;
        y = rand() % HEIGHT;
        pthread_create(&threads[i], NULL, percolate, (void*)&y);
    }

    for (int i = 0; i < N_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    print_grid();

    return 0;
}