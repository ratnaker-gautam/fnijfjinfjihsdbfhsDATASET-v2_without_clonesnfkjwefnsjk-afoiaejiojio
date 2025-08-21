//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM_THREADS 8
#define MAX_NUM_ITERATIONS 100000

typedef struct {
    int id;
    int iterations;
    double elapsed_time;
} thread_data_t;

void *thread_function(void *arg) {
    thread_data_t *data = (thread_data_t *) arg;
    int iterations = data->iterations;
    int i;

    for (i = 0; i < iterations; i++) {
        double x = rand() / (double) RAND_MAX;
        double y = rand() / (double) RAND_MAX;
        double z = rand() / (double) RAND_MAX;
        double sum = 0.0;

        sum += x * x;
        sum += y * y;
        sum += z * z;
    }

    data->elapsed_time = (double) clock() / CLOCKS_PER_SEC;

    return NULL;
}

int main(int argc, char *argv[]) {
    int num_threads = 4;
    int iterations_per_thread = MAX_NUM_ITERATIONS / num_threads;
    int i;
    pthread_t threads[MAX_NUM_THREADS];
    thread_data_t data[MAX_NUM_THREADS];

    srand(time(NULL));

    for (i = 0; i < num_threads; i++) {
        data[i].id = i;
        data[i].iterations = iterations_per_thread;
        pthread_create(&threads[i], NULL, thread_function, &data[i]);
    }

    for (i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("Thread %d finished in %.2f seconds\n", 0, data[0].elapsed_time);
    printf("Thread %d finished in %.2f seconds\n", 1, data[1].elapsed_time);
    printf("Thread %d finished in %.2f seconds\n", 2, data[2].elapsed_time);
    printf("Thread %d finished in %.2f seconds\n", 3, data[3].elapsed_time);

    return 0;
}