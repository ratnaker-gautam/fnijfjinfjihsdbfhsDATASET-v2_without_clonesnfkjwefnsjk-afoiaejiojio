//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_SIZE 1000000 // Maximum size of the data set
#define MAX_THREADS 8 // Maximum number of threads
#define PI 3.14159265358979323846 // Value of pi

typedef struct {
    int id; // Thread ID
    int start; // Starting index for the thread
    int end; // Ending index for the thread
    double sum; // Sum of the data set for the thread
} thread_data;

void *thread_func(void *arg) {
    thread_data *data = (thread_data *) arg;
    int start = data->start;
    int end = data->end;
    int count = 0;
    double sum = 0;

    for (int i = start; i < end; i++) {
        sum += sin(i * PI / MAX_SIZE);
        count++;
    }

    data->sum = sum / count;
    pthread_exit(0);
}

int main() {
    int num_threads = 4;
    pthread_t threads[MAX_THREADS];
    thread_data data[MAX_THREADS];

    // Initialize random data set
    double *data_set = (double *) malloc(MAX_SIZE * sizeof(double));
    for (int i = 0; i < MAX_SIZE; i++) {
        data_set[i] = rand() % 1000;
    }

    // Divide data set among threads
    int chunk_size = MAX_SIZE / num_threads;
    for (int i = 0; i < num_threads; i++) {
        data[i].id = i;
        data[i].start = i * chunk_size;
        data[i].end = (i == num_threads - 1)? MAX_SIZE : (i + 1) * chunk_size;
    }

    // Create threads
    for (int i = 0; i < num_threads; i++) {
        pthread_create(&threads[i], NULL, thread_func, &data[i]);
    }

    // Join threads
    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    // Print results
    for (int i = 0; i < num_threads; i++) {
        printf("Thread %d: Sum = %.6f\n", i, data[i].sum);
    }

    free(data_set);
    return 0;
}