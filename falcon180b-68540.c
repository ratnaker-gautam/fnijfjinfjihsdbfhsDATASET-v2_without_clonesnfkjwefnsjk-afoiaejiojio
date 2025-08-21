//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define NUM_THREADS 4
#define NUM_ITERATIONS 1000000

typedef struct {
    int id;
    double result;
} thread_data_t;

void *thread_function(void *arg) {
    thread_data_t *data = (thread_data_t *) arg;
    int id = data->id;
    double result = 0.0;

    for(int i=0; i<NUM_ITERATIONS; i++) {
        result += sin(i*3.14159265359/NUM_ITERATIONS);
    }

    data->result = result;

    return NULL;
}

int main(int argc, char *argv[]) {
    pthread_t threads[NUM_THREADS];
    thread_data_t data[NUM_THREADS];

    srand(time(NULL));

    for(int i=0; i<NUM_THREADS; i++) {
        data[i].id = i+1;
        pthread_create(&threads[i], NULL, thread_function, (void *)&data[i]);
    }

    for(int i=0; i<NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    double total_result = 0.0;

    for(int i=0; i<NUM_THREADS; i++) {
        total_result += data[i].result;
    }

    printf("Total result: %lf\n", total_result);

    return 0;
}