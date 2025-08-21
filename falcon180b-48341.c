//Falcon-180B DATASET v1.0 Category: Arithmetic ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <limits.h>
#include <float.h>

#define NUM_THREADS 4

// Define the data structure for each thread
typedef struct {
    int id;
    double start_num;
    double end_num;
} thread_data_t;

// Function to be executed by each thread
void *sum_thread(void *arg) {
    thread_data_t *data = (thread_data_t *) arg;
    double sum = 0.0;
    int i;

    for (i = data->start_num; i <= data->end_num; i++) {
        sum += i;
    }

    pthread_exit((void *) &sum);
}

// Function to divide the work among multiple threads
void divide_work(double start_num, double end_num, int num_threads, thread_data_t *threads) {
    double range = end_num - start_num;
    double chunk_size = range / num_threads;

    int i;
    for (i = 0; i < num_threads; i++) {
        threads[i].id = i + 1;
        threads[i].start_num = start_num + i * chunk_size;
        threads[i].end_num = threads[i].start_num + chunk_size - 1;
    }
}

// Function to create and join threads
void *runner(void *arg) {
    thread_data_t *threads = (thread_data_t *) arg;
    pthread_t threads_id[NUM_THREADS];
    int rc;
    void *thread_return;

    int i;
    for (i = 0; i < NUM_THREADS; i++) {
        rc = pthread_create(&threads_id[i], NULL, sum_thread, &threads[i]);
        if (rc) {
            printf("Error: unable to create thread, %d\n", rc);
            exit(-1);
        }
    }

    for (i = 0; i < NUM_THREADS; i++) {
        rc = pthread_join(threads_id[i], &thread_return);
        if (rc) {
            printf("Error: unable to join thread, %d\n", rc);
            exit(-1);
        }

        double *sum_ptr = (double *) thread_return;
        printf("Thread %d calculated sum: %f\n", (*sum_ptr));
    }

    return 0;
}

int main() {
    double start_num = 1.0;
    double end_num = 1000000.0;
    int num_threads = NUM_THREADS;
    thread_data_t threads[NUM_THREADS];

    divide_work(start_num, end_num, num_threads, threads);

    runner(threads);

    return 0;
}