//Falcon-180B DATASET v1.0 Category: Arithmetic ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <math.h>

#define MAX_NUM_THREADS 32
#define MAX_NUM_OPERATIONS 100

typedef struct {
    int id;
    int result;
} ThreadResult;

void *perform_operation(void *arg) {
    int op = *(int *) arg;
    int result = 0;

    switch (op) {
        case 0:
            result = 1 + 2;
            break;
        case 1:
            result = 3 * 4;
            break;
        case 2:
            result = 5 - 6;
            break;
        case 3:
            result = 7 / 8;
            break;
        default:
            result = 0;
            break;
    }

    ThreadResult *thread_result = (ThreadResult *) malloc(sizeof(ThreadResult));
    thread_result->id = op;
    thread_result->result = result;

    pthread_exit(thread_result);
}

int main() {
    pthread_t threads[MAX_NUM_THREADS];
    ThreadResult results[MAX_NUM_THREADS];
    int num_threads = 0;
    int num_operations = 0;

    srand(time(NULL));

    while (num_threads < MAX_NUM_THREADS || num_operations < MAX_NUM_OPERATIONS) {
        int op = rand() % 4;

        if (op!= 3 || num_operations < MAX_NUM_OPERATIONS) {
            pthread_create(&threads[num_threads], NULL, perform_operation, &op);
            num_threads++;
            num_operations++;
        }
    }

    for (int i = 0; i < num_threads; i++) {
        void *thread_result;
        pthread_join(threads[i], &thread_result);
        results[i] = *(ThreadResult *) thread_result;
        free(thread_result);
    }

    printf("Thread %d performed operation %d and got result %d\n", results[0].id, results[0].id, results[0].result);
    printf("Thread %d performed operation %d and got result %d\n", results[1].id, results[1].id, results[1].result);
    printf("Thread %d performed operation %d and got result %d\n", results[2].id, results[2].id, results[2].result);
    printf("Thread %d performed operation %d and got result %d\n", results[3].id, results[3].id, results[3].result);

    return 0;
}