//Falcon-180B DATASET v1.0 Category: Task Scheduler ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>
#include <unistd.h>

#define NUM_THREADS 5
#define STACK_SIZE 1024
#define PRIORITY 2

void *thread_function(void *param);

int main() {
    pthread_t threads[NUM_THREADS];
    int rc, i;
    time_t start_time, end_time;
    struct tm *tm_start, *tm_end;

    // Initialize random seed
    srand(time(NULL));

    // Create threads
    for (i = 0; i < NUM_THREADS; i++) {
        rc = pthread_create(&threads[i], NULL, thread_function, (void *)i);
        if (rc) {
            printf("Error: unable to create thread, %d\n", rc);
            exit(-1);
        }
    }

    // Join threads
    for (i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}

void *thread_function(void *param) {
    int id = (int)param;
    int priority = PRIORITY;
    int quantum = 2;

    // Set thread priority
    if (pthread_setschedparam(pthread_self(), SCHED_RR, &param)!= 0) {
        printf("Error: unable to set thread priority\n");
        exit(-1);
    }

    // Loop until time quantum is over
    while (quantum-- > 0) {
        printf("Thread %d is running...\n", id);
        usleep(rand() % 1000000);
    }

    return NULL;
}