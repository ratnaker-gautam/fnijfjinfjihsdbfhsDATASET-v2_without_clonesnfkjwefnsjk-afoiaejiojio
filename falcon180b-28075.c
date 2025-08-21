//Falcon-180B DATASET v1.0 Category: Recursive ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_THREADS 5

int count = 0;

void *runner(void *param);

int main() {
    pthread_t thread_id[NUM_THREADS];
    int i;

    // Create threads
    for (i = 0; i < NUM_THREADS; i++) {
        pthread_create(&thread_id[i], NULL, runner, (void *)i);
    }

    // Join threads
    for (i = 0; i < NUM_THREADS; i++) {
        pthread_join(thread_id[i], NULL);
    }

    printf("Final count: %d\n", count);
    return 0;
}

void *runner(void *param) {
    int id = *(int *)param;
    int local_count = 0;

    printf("Thread %d started\n", id);

    // Recursive function call
    count_recursive(id, &local_count);

    printf("Thread %d finished with local count %d\n", id, local_count);
    pthread_exit(0);
}

void count_recursive(int id, int *count_ptr) {
    int i;

    (*count_ptr)++;
    printf("Thread %d counted to %d\n", id, (*count_ptr));

    if ((*count_ptr) < 10) {
        pthread_t thread_id;
        pthread_create(&thread_id, NULL, runner, (void *)id);
        pthread_join(thread_id, NULL);
    }
}