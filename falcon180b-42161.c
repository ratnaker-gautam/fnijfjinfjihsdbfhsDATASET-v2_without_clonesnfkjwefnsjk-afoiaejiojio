//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_THREADS 4
#define NUM_ITERATIONS 1000000

int shared_data[NUM_THREADS];

void *thread_func(void *param) {
    int id = *(int *) param;
    int i;

    for (i = 0; i < NUM_ITERATIONS; i++) {
        shared_data[id]++;
    }

    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    int i;
    int rc;
    struct timespec start, end;

    srand(time(NULL));

    for (i = 0; i < NUM_THREADS; i++) {
        shared_data[i] = rand() % 100;
        rc = pthread_create(&threads[i], NULL, thread_func, &i);
        if (rc) {
            printf("Error: unable to create thread, %d\n", rc);
            exit(-1);
        }
    }

    for (i = 0; i < NUM_THREADS; i++) {
        rc = pthread_join(threads[i], NULL);
        if (rc) {
            printf("Error: unable to join thread, %d\n", rc);
            exit(-1);
        }
    }

    clock_gettime(CLOCK_REALTIME, &start);
    for (i = 0; i < NUM_THREADS; i++) {
        if (shared_data[i]!= (NUM_ITERATIONS * NUM_THREADS)) {
            printf("Error: shared data not updated correctly\n");
            exit(-1);
        }
    }
    clock_gettime(CLOCK_REALTIME, &end);

    double elapsed_time = (end.tv_sec - start.tv_sec) +
        (end.tv_nsec - start.tv_nsec) / 1000000000.0;

    printf("Elapsed time: %lf seconds\n", elapsed_time);

    return 0;
}