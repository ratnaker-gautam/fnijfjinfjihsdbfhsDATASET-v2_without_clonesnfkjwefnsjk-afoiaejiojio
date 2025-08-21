//Falcon-180B DATASET v1.0 Category: Threading Library Implementation ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <time.h>

#define NUM_THREADS 5
#define NUM_SEMAPHORES 3
#define MAX_VALUE 100

int values[NUM_SEMAPHORES];
sem_t semaphores[NUM_SEMAPHORES];

void init_semaphores(void) {
    int i;
    for (i = 0; i < NUM_SEMAPHORES; i++) {
        sem_init(&semaphores[i], 0, MAX_VALUE);
        values[i] = MAX_VALUE;
    }
}

void down(sem_t *sem) {
    if (sem_wait(sem)!= 0) {
        printf("Error waiting for semaphore\n");
        exit(1);
    }
}

void up(sem_t *sem) {
    if (sem_post(sem)!= 0) {
        printf("Error posting to semaphore\n");
        exit(1);
    }
}

void *thread_func(void *arg) {
    int thread_id = *(int *) arg;
    int i;

    printf("Thread %d started\n", thread_id);
    for (i = 0; i < NUM_SEMAPHORES; i++) {
        down(&semaphores[i]);
        values[i]--;
        printf("Thread %d decremented semaphore %d (value now %d)\n",
               thread_id, i, values[i]);
        up(&semaphores[i]);
    }

    printf("Thread %d finished\n", thread_id);
    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    int i, rc;
    void *status;

    srand(time(NULL));

    init_semaphores();

    for (i = 0; i < NUM_THREADS; i++) {
        rc = pthread_create(&threads[i], NULL, thread_func, (void *) &i);
        if (rc) {
            printf("Error creating thread %d\n", i);
            exit(1);
        }
    }

    for (i = 0; i < NUM_THREADS; i++) {
        rc = pthread_join(threads[i], &status);
        if (rc) {
            printf("Error joining thread %d\n", i);
            exit(1);
        }
    }

    return 0;
}