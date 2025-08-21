//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define NUM_WORKERS 4
#define NUM_ITERATIONS 1000000

typedef struct {
    int id;
    double result;
} worker_result_t;

void *worker_thread(void *arg) {
    int id = *(int *) arg;
    double result = 0.0;

    for (int i = 0; i < NUM_ITERATIONS; i++) {
        double x = rand() / (double) RAND_MAX;
        double y = rand() / (double) RAND_MAX;
        if (x * x + y * y <= 1.0) {
            result += 1.0;
        }
    }

    worker_result_t *wr = malloc(sizeof(worker_result_t));
    wr->id = id;
    wr->result = result;

    pthread_exit(wr);
}

int main() {
    pthread_t threads[NUM_WORKERS];
    worker_result_t results[NUM_WORKERS];

    srand(time(NULL));

    for (int i = 0; i < NUM_WORKERS; i++) {
        int rc = pthread_create(&threads[i], NULL, worker_thread, (void *) &i);
        if (rc) {
            printf("Error: unable to create thread, %d\n", rc);
            exit(-1);
        }
    }

    for (int i = 0; i < NUM_WORKERS; i++) {
        void *ret;
        int rc = pthread_join(threads[i], &ret);
        if (rc) {
            printf("Error: unable to join thread, %d\n", rc);
            exit(-1);
        }

        worker_result_t *wr = ret;
        printf("Worker %d completed %d iterations with a result of %.2f\n",
               wr->id, NUM_ITERATIONS, wr->result);
    }

    double total_result = 0.0;
    for (int i = 0; i < NUM_WORKERS; i++) {
        total_result += results[i].result;
    }

    double pi = 4.0 * total_result / NUM_ITERATIONS;
    printf("The value of pi is approximately %.6f\n", pi);

    return 0;
}