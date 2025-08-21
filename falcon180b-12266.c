//Falcon-180B DATASET v1.0 Category: Text to ASCII art generator ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>
#include <math.h>

#define WIDTH 80
#define HEIGHT 50
#define NUM_THREADS 4

typedef struct {
    int id;
    int start_row;
    int end_row;
    int start_col;
    int end_col;
} thread_data_t;

void *thread_func(void *arg) {
    thread_data_t *data = (thread_data_t *) arg;
    int row, col;

    for (row = data->start_row; row < data->end_row; row++) {
        for (col = data->start_col; col < data->end_col; col++) {
            if (row % 2 == 0 && col % 2 == 0) {
                printf("  ");
            } else {
                printf("██");
            }
        }
        printf("\n");
    }

    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    thread_data_t data[NUM_THREADS];
    int i, j;

    srand(time(NULL));

    for (i = 0; i < NUM_THREADS; i++) {
        data[i].id = i + 1;
        data[i].start_row = rand() % HEIGHT;
        data[i].end_row = data[i].start_row + HEIGHT / NUM_THREADS;
        data[i].start_col = rand() % WIDTH;
        data[i].end_col = data[i].start_col + WIDTH / NUM_THREADS;
    }

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, thread_func, &data[i]);
    }

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}