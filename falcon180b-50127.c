//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 1000000
#define NUM_THREADS 4

int A[MAX_SIZE];
int B[MAX_SIZE];
int C[MAX_SIZE];

void *sum_thread(void *arg) {
    int thread_id = *(int *) arg;
    int start_idx = thread_id * (MAX_SIZE / NUM_THREADS);
    int end_idx = (thread_id + 1) * (MAX_SIZE / NUM_THREADS);

    for (int i = start_idx; i < end_idx; i++) {
        A[i] += B[i];
    }

    return NULL;
}

int main() {
    int i;
    srand(time(NULL));

    for (i = 0; i < MAX_SIZE; i++) {
        A[i] = rand() % 10;
        B[i] = rand() % 10;
    }

    pthread_t threads[NUM_THREADS];

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, sum_thread, (void *) &i);
    }

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    for (i = 0; i < MAX_SIZE; i++) {
        C[i] = A[i] + B[i];
    }

    for (i = 0; i < MAX_SIZE; i++) {
        if (C[i]!= (A[i] + B[i])) {
            printf("Error at index %d\n", i);
            exit(1);
        }
    }

    printf("All tests passed\n");

    return 0;
}