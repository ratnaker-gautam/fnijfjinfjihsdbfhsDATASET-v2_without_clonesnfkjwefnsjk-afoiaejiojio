//Falcon-180B DATASET v1.0 Category: Threading Library Implementation ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define MAX_THREADS 10
#define STACK_SIZE 1024

// Struct to hold thread info
typedef struct {
    pthread_t thread_id;
    void *(*start_routine)(void *);
    void *arg;
} thread_info_t;

// Function prototypes
void *thread_start(void *arg);
int create_threads(thread_info_t threads[], int count);

int main() {
    thread_info_t threads[MAX_THREADS];
    int num_threads = 5;

    printf("Creating %d threads...\n", num_threads);
    if (create_threads(threads, num_threads)!= 0) {
        printf("Error creating threads\n");
        return 1;
    }

    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads[i].thread_id, NULL);
    }

    return 0;
}

void *thread_start(void *arg) {
    int tid = *(int *) arg;
    printf("Thread %d started\n", tid);
    sleep(1);
    printf("Thread %d finished\n", tid);
    return NULL;
}

int create_threads(thread_info_t threads[], int count) {
    int rc;
    for (int i = 0; i < count; i++) {
        threads[i].start_routine = thread_start;
        threads[i].arg = &i;
        rc = pthread_create(&threads[i].thread_id, NULL, threads[i].start_routine, threads[i].arg);
        if (rc) {
            printf("Error creating thread %d\n", i);
            return rc;
        }
    }
    return 0;
}