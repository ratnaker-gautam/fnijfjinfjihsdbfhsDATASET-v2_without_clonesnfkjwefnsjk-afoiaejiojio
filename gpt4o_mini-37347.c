//GPT-4o-mini DATASET v1.0 Category: Math exercise ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <math.h>
#include <time.h>

#define NUM_THREADS 8
#define NUM_ITERATIONS 1000000

long total_inside_circle = 0;
pthread_mutex_t mutex;

void *estimate_pi(void *threadid) {
    long tid = (long)threadid;
    long inside_circle = 0;
    unsigned int seed = time(NULL) ^ (tid << 16);

    for (long i = 0; i < NUM_ITERATIONS; i++) {
        double x = (double)rand_r(&seed) / RAND_MAX;
        double y = (double)rand_r(&seed) / RAND_MAX;

        if (sqrt(x * x + y * y) <= 1.0) {
            inside_circle++;
        }
    }

    pthread_mutex_lock(&mutex);
    total_inside_circle += inside_circle;
    pthread_mutex_unlock(&mutex);

    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    pthread_mutex_init(&mutex, NULL);
    clock_t start_time = clock();

    for (long t = 0; t < NUM_THREADS; t++) {
        if (pthread_create(&threads[t], NULL, estimate_pi, (void *)t)) {
            fprintf(stderr, "Error creating thread\n");
            return 1;
        }
    }

    for (long t = 0; t < NUM_THREADS; t++) {
        pthread_join(threads[t], NULL);
    }

    double pi = ((double)total_inside_circle / (NUM_THREADS * NUM_ITERATIONS)) * 4.0;
    clock_t end_time = clock();

    printf("Estimated value of pi: %f\n", pi);
    printf("Total points inside circle: %ld\n", total_inside_circle);
    printf("Execution time: %f seconds\n", (double)(end_time - start_time) / CLOCKS_PER_SEC);

    pthread_mutex_destroy(&mutex);
    return 0;
}