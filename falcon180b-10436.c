//Falcon-180B DATASET v1.0 Category: Fitness Tracker ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <time.h>

#define NUM_WORKERS 5
#define MAX_STEPS 10000

typedef struct {
    int id;
    int steps;
} worker_t;

worker_t workers[NUM_WORKERS];

sem_t step_sem;

void *worker_thread(void *arg) {
    int worker_id = *(int *) arg;
    int steps = 0;

    while (steps < MAX_STEPS) {
        sem_wait(&step_sem);
        steps++;
        printf("Worker %d took a step. Steps taken: %d\n", worker_id, steps);
        fflush(stdout);
        sleep(1);
        sem_post(&step_sem);
    }

    return NULL;
}

int main() {
    int i;
    pthread_t threads[NUM_WORKERS];

    sem_init(&step_sem, 0, 1);

    for (i = 0; i < NUM_WORKERS; i++) {
        workers[i].id = i + 1;
        pthread_create(&threads[i], NULL, worker_thread, &workers[i].id);
    }

    for (i = 0; i < NUM_WORKERS; i++) {
        pthread_join(threads[i], NULL);
    }

    sem_destroy(&step_sem);

    return 0;
}