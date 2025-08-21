//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define NUM_THREADS 4
#define NUM_SAMPLES 10000000

typedef struct {
    int id;
    double sum;
} thread_data_t;

void *thread_func(void *arg) {
    thread_data_t *data = (thread_data_t *) arg;
    int id = data->id;
    double sum = 0.0;

    for (int i = 0; i < NUM_SAMPLES; i++) {
        double x = rand() / (double) RAND_MAX;
        double y = rand() / (double) RAND_MAX;
        sum += sqrt(pow(x, 2.0) + pow(y, 2.0));
    }

    data->sum = sum;

    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    thread_data_t data[NUM_THREADS];

    srand(time(NULL));

    for (int i = 0; i < NUM_THREADS; i++) {
        data[i].id = i;
        pthread_create(&threads[i], NULL, thread_func, &data[i]);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    double total_sum = 0.0;

    for (int i = 0; i < NUM_THREADS; i++) {
        total_sum += data[i].sum;
    }

    printf("Total sum: %lf\n", total_sum);

    return 0;
}