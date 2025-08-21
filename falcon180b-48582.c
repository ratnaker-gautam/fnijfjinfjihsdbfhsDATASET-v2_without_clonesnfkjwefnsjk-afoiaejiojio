//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <time.h>

#define HEIGHT 10
#define WIDTH 10
#define NUM_THREADS 4
#define NUM_DROPS 100
#define PROBABILITY 0.5

typedef struct {
    int x, y;
    int status;
} Cell;

Cell grid[HEIGHT][WIDTH];
pthread_mutex_t mutex;

void init_grid() {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            grid[i][j].status = 0;
        }
    }
}

void create_threads(void *param) {
    int thread_id = *(int *) param;
    srand(time(NULL) + thread_id);

    int x, y;
    for (int i = 0; i < NUM_DROPS; i++) {
        x = rand() % HEIGHT;
        y = rand() % WIDTH;

        pthread_mutex_lock(&mutex);
        if (grid[x][y].status == 0) {
            grid[x][y].status = 1;
        }
        pthread_mutex_unlock(&mutex);

        usleep(100000);
    }
}

int main() {
    pthread_t threads[NUM_THREADS];
    int thread_ids[NUM_THREADS];

    init_grid();

    int i;
    for (i = 0; i < NUM_THREADS; i++) {
        thread_ids[i] = i;
        pthread_create(&threads[i], NULL, create_threads, &thread_ids[i]);
    }

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    int count = 0;
    for (i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (grid[i][j].status == 1) {
                count++;
            }
        }
    }

    printf("Total number of drops: %d\n", NUM_DROPS);
    printf("Number of drops that went through: %d\n", count);

    return 0;
}