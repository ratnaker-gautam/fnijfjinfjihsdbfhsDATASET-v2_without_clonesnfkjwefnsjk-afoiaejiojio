//GPT-4o-mini DATASET v1.0 Category: Data mining ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <math.h>
#include <time.h>

#define NUM_THREADS 4
#define DATA_POINTS 1000
#define POINTS_PER_THREAD (DATA_POINTS / NUM_THREADS)

typedef struct {
    int *data;
    int start;
    int end;
    double mean;
    double stddev;
} ThreadData;

void *analyze_data(void *arg) {
    ThreadData *thread_data = (ThreadData *)arg;
    int sum = 0;
    double sum_squared_diff = 0;

    for (int i = thread_data->start; i < thread_data->end; i++) {
        sum += thread_data->data[i];
    }

    int count = thread_data->end - thread_data->start;
    thread_data->mean = (double)sum / count;

    for (int i = thread_data->start; i < thread_data->end; i++) {
        sum_squared_diff += pow(thread_data->data[i] - thread_data->mean, 2);
    }
    
    thread_data->stddev = sqrt(sum_squared_diff / count);
    
    pthread_exit(NULL);
}

void generate_data(int *data, int size) {
    srand(time(NULL));
    for (int i = 0; i < size; i++) {
        data[i] = rand() % 100; // Generate random data points between 0 and 99
    }
}

int main() {
    pthread_t threads[NUM_THREADS];
    ThreadData thread_data[NUM_THREADS];
    int data[DATA_POINTS];
    double global_mean = 0.0;
    double global_stddev = 0.0;

    generate_data(data, DATA_POINTS);

    for (int i = 0; i < NUM_THREADS; i++) {
        thread_data[i].data = data;
        thread_data[i].start = i * POINTS_PER_THREAD;
        thread_data[i].end = (i + 1) * POINTS_PER_THREAD;
        pthread_create(&threads[i], NULL, analyze_data, (void *)&thread_data[i]);
    }
    
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
        global_mean += thread_data[i].mean;
        global_stddev += thread_data[i].stddev;
    }

    global_mean /= NUM_THREADS;

    printf("Global Mean: %f\n", global_mean);
    printf("Thread Standards Deviations:\n");
    for (int i = 0; i < NUM_THREADS; i++) {
        printf("Thread %d Std Dev: %f\n", i, thread_data[i].stddev);
    }

    return 0;
}