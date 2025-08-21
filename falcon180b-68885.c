//Falcon-180B DATASET v1.0 Category: Threading Library Implementation ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

/* Define the maximum number of threads */
#define MAX_THREADS 10

/* Define the maximum value for the range */
#define MAX_VALUE 1000000

/* Define the number of iterations per thread */
#define ITERATIONS_PER_THREAD (MAX_VALUE / MAX_THREADS)

/* Define the structure for passing data to threads */
typedef struct {
    int start;
    int end;
} thread_data;

/* Define the function for each thread to execute */
void *sum_range(void *arg) {
    int i, sum = 0;
    thread_data *data = (thread_data *) arg;

    /* Calculate the sum for the assigned range */
    for (i = data->start; i <= data->end; i++) {
        sum += i;
    }

    /* Return the calculated sum */
    return (void *) sum;
}

/* Define the main function */
int main() {
    pthread_t threads[MAX_THREADS];
    int i, rc;
    thread_data data[MAX_THREADS];

    /* Initialize the data for each thread */
    for (i = 0; i < MAX_THREADS; i++) {
        data[i].start = i * ITERATIONS_PER_THREAD;
        data[i].end = (i == MAX_THREADS - 1)? MAX_VALUE : (i + 1) * ITERATIONS_PER_THREAD;
    }

    /* Create the threads */
    for (i = 0; i < MAX_THREADS; i++) {
        rc = pthread_create(&threads[i], NULL, sum_range, &data[i]);
        if (rc) {
            printf("Error: unable to create thread, %d\n", rc);
            exit(-1);
        }
    }

    /* Join the threads */
    for (i = 0; i < MAX_THREADS; i++) {
        rc = pthread_join(threads[i], NULL);
        if (rc) {
            printf("Error: unable to join thread, %d\n", rc);
            exit(-1);
        }
    }

    /* Print the total sum */
    int total_sum = 0;
    for (i = 0; i < MAX_THREADS; i++) {
        total_sum += *(int *) data[i].start;
    }

    printf("Total sum: %d\n", total_sum);

    return 0;
}