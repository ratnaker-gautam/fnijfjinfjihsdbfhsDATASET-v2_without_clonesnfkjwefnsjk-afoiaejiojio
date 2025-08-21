//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_THREADS 10
#define NUM_ELEMENTS 1000000

typedef struct {
    int id;
    double start_time;
    double end_time;
} thread_data;

void *runner(void *param) {
    int thread_id = *(int *) param;
    double start_time = clock();

    // Do some computationally intensive work here
    for(int i = 0; i < NUM_ELEMENTS; i++) {
        //...
    }

    double end_time = clock();

    thread_data *data = (thread_data *) malloc(sizeof(thread_data));
    data->id = thread_id;
    data->start_time = start_time;
    data->end_time = end_time;

    pthread_exit(data);
}

int main() {
    pthread_t threads[MAX_THREADS];
    thread_data *results[MAX_THREADS];

    srand(time(NULL));

    for(int i = 0; i < MAX_THREADS; i++) {
        int thread_id = rand() % MAX_THREADS;
        pthread_create(&threads[thread_id], NULL, runner, &thread_id);
    }

    for(int i = 0; i < MAX_THREADS; i++) {
        void *retval;
        pthread_join(threads[i], &retval);
        thread_data *data = (thread_data *) retval;
        results[data->id] = data;
    }

    // Print results
    for(int i = 0; i < MAX_THREADS; i++) {
        thread_data *data = results[i];
        printf("Thread %d: Start time: %f, End time: %f\n", data->id, data->start_time, data->end_time);
    }

    return 0;
}