//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: complex
#include <stdlib.h>
#include <stdio.h>
#include <math.h>
#include <time.h>

#define MAX_THREADS 100
#define MAX_DATA_SIZE 1000000

typedef struct {
    int id;
    int start;
    int end;
} thread_data_t;

void *thread_func(void *arg) {
    thread_data_t *data = (thread_data_t *) arg;
    int sum = 0;
    int i;

    for (i = data->start; i <= data->end; i++) {
        sum += i;
    }

    pthread_exit(0);
}

int main() {
    int num_threads;
    int data_size;
    int i, j;
    pthread_t threads[MAX_THREADS];
    thread_data_t data[MAX_THREADS];
    int *data_ptr;

    printf("Enter number of threads: ");
    scanf("%d", &num_threads);

    printf("Enter data size: ");
    scanf("%d", &data_size);

    srand(time(NULL));
    int *data_array = (int *) malloc(data_size * sizeof(int));

    for (i = 0; i < data_size; i++) {
        data_array[i] = rand() % 100000;
    }

    for (i = 0; i < num_threads; i++) {
        data[i].id = i;
        data[i].start = i * data_size / num_threads;
        data[i].end = (i + 1) * data_size / num_threads - 1;
    }

    for (i = 0; i < num_threads; i++) {
        pthread_create(&threads[i], NULL, thread_func, &data[i]);
    }

    for (i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    free(data_array);

    return 0;
}