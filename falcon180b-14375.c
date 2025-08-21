//Falcon-180B DATASET v1.0 Category: Pathfinding algorithms ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define NUM_THREADS 4
#define NUM_ROWS 20
#define NUM_COLS 30

struct {
    int row;
    int col;
} start, end;

void *runner(void *param);

int main() {
    int i, j;
    srand(time(NULL));

    start.row = rand() % NUM_ROWS;
    start.col = rand() % NUM_COLS;

    end.row = rand() % NUM_ROWS;
    end.col = rand() % NUM_COLS;

    printf("Start: (%d, %d)\n", start.row, start.col);
    printf("End: (%d, %d)\n", end.row, end.col);

    pthread_t threads[NUM_THREADS];

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, runner, (void *)i);
    }

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}

void *runner(void *param) {
    int id = (int)param;
    int row, col;

    row = rand() % NUM_ROWS;
    col = rand() % NUM_COLS;

    while (1) {
        if (row == start.row && col == start.col) {
            printf("Thread %d found the starting point\n", id);
            break;
        }

        if (row == end.row && col == end.col) {
            printf("Thread %d found the ending point\n", id);
            return NULL;
        }

        if (row < 0 || row >= NUM_ROWS || col < 0 || col >= NUM_COLS) {
            printf("Thread %d went out of bounds\n", id);
            return NULL;
        }

        row += rand() % 3 - 1;
        col += rand() % 3 - 1;
    }
}