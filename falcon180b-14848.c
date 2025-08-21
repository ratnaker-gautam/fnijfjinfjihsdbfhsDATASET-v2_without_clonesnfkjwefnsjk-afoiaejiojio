//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define NUM_THREADS 4
#define NUM_ITERATIONS 1000000
#define PI 3.14159265358979323846

void *thread_func(void *arg) {
    int thread_id = (int) arg;
    double sum = 0.0;
    int count = 0;

    for (int i = thread_id * (NUM_ITERATIONS / NUM_THREADS); i < (thread_id + 1) * (NUM_ITERATIONS / NUM_THREADS); i++) {
        double x = (double) i / NUM_ITERATIONS;
        double y = sin(2 * PI * x);
        sum += y;
        count++;
    }

    double avg = sum / count;
    printf("Thread %d calculated the average sin(2*pi*x) as %f\n", thread_id, avg);

    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    int rc;
    void *status;
    double start_time = clock();

    for (int i = 0; i < NUM_THREADS; i++) {
        rc = pthread_create(&threads[i], NULL, thread_func, (void *) i);
        if (rc) {
            printf("Error: unable to create thread, %d\n", rc);
            exit(-1);
        }
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        rc = pthread_join(threads[i], &status);
        if (rc) {
            printf("Error: unable to join thread, %d\n", rc);
            exit(-1);
        }
    }

    double end_time = clock();
    double elapsed_time = (end_time - start_time) / (double) CLOCKS_PER_SEC;

    printf("The program took %f seconds to complete\n", elapsed_time);

    return 0;
}