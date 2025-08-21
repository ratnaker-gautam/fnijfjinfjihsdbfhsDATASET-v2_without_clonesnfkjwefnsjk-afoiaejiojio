//Falcon-180B DATASET v1.0 Category: Task Scheduler ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

#define NUM_THREADS 5
#define STACK_SIZE 4096

void *thread_func(void *data);

int main() {
    pthread_t threads[NUM_THREADS];
    int rc;
    int i;
    struct timespec start_time, end_time;

    for (i = 0; i < NUM_THREADS; i++) {
        rc = pthread_create(&threads[i], NULL, thread_func, (void *)i);
        if (rc) {
            printf("Error: unable to create thread %d, %d\n", i, rc);
            exit(-1);
        }
    }

    for (i = 0; i < NUM_THREADS; i++) {
        rc = pthread_join(threads[i], NULL);
        if (rc) {
            printf("Error: unable to join with thread %d, %d\n", i, rc);
            exit(-1);
        }
    }

    return 0;
}

void *thread_func(void *data) {
    int id = (int)data;
    int i;
    struct timespec sleep_time;

    printf("Thread %d started\n", id);

    for (i = 0; i < 5; i++) {
        printf("Thread %d is running\n", id);
        sleep_time.tv_sec = 1;
        sleep_time.tv_nsec = 0;
        nanosleep(&sleep_time, NULL);
    }

    printf("Thread %d finished\n", id);

    return NULL;
}