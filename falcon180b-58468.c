//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define NUM_THREADS 4
#define NUM_ITERATIONS 1000000
#define PI 3.14159265358979323846

typedef struct {
    int id;
    double sum;
} thread_data_t;

void *thread_func(void *arg) {
    thread_data_t *data = (thread_data_t *) arg;
    int id = data->id;
    double sum = 0.0;
    int i;

    for (i = 0; i < NUM_ITERATIONS; i++) {
        sum += pow(i, 2);
    }

    printf("Thread %d calculated the sum of squares as %lf\n", id, sum);

    pthread_exit(0);
}

int main() {
    pthread_t threads[NUM_THREADS];
    thread_data_t data[NUM_THREADS];
    int i;

    for (i = 0; i < NUM_THREADS; i++) {
        data[i].id = i + 1;
        data[i].sum = 0.0;
    }

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, thread_func, &data[i]);
    }

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    double total_sum = 0.0;
    for (i = 0; i < NUM_THREADS; i++) {
        total_sum += data[i].sum;
    }

    printf("Total sum of squares: %lf\n", total_sum);

    return 0;
}