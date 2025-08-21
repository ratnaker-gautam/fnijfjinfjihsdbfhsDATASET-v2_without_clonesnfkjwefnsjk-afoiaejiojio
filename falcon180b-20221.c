//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define NUM_THREADS 4
#define NUM_ROWS 1000000
#define NUM_COLS 1000

int *data;

void *thread_func(void *param) {
    int id = *(int *) param;
    int start = id * NUM_ROWS / NUM_THREADS;
    int end = (id + 1) * NUM_ROWS / NUM_THREADS;

    for (int i = start; i < end; i++) {
        for (int j = 0; j < NUM_COLS; j++) {
            data[i * NUM_COLS + j] = rand() % 10;
        }
    }

    return NULL;
}

int main() {
    srand(time(NULL));

    data = (int *) malloc(NUM_ROWS * NUM_COLS * sizeof(int));

    pthread_t threads[NUM_THREADS];

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, thread_func, &i);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    int sum = 0;

    for (int i = 0; i < NUM_ROWS; i++) {
        for (int j = 0; j < NUM_COLS; j++) {
            sum += data[i * NUM_COLS + j];
        }
    }

    printf("Sum: %d\n", sum);

    free(data);

    return 0;
}