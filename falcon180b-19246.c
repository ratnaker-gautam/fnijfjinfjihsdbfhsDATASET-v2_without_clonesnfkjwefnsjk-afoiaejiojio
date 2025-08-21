//Falcon-180B DATASET v1.0 Category: Benchmarking ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ROWS 1000000
#define NUM_COLS 1000000
#define NUM_THREADS 8
#define NUM_ITERATIONS 100

typedef struct {
    int row;
    int col;
} Cell;

void *thread_func(void *arg) {
    int thread_id = *(int *) arg;
    Cell *cell = (Cell *) malloc(sizeof(Cell));
    cell->row = thread_id * NUM_ROWS / NUM_THREADS;
    cell->col = thread_id % NUM_COLS;

    for (int i = 0; i < NUM_ITERATIONS; i++) {
        int sum = 0;
        for (int j = 0; j < NUM_ROWS; j++) {
            sum += j;
        }
        cell->row += sum;
        cell->col += sum;
    }

    free(cell);
    return NULL;
}

int main() {
    int num_threads = NUM_THREADS;
    pthread_t threads[num_threads];
    int ids[num_threads];

    srand(time(NULL));

    for (int i = 0; i < num_threads; i++) {
        ids[i] = i;
        pthread_create(&threads[i], NULL, thread_func, &ids[i]);
    }

    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}