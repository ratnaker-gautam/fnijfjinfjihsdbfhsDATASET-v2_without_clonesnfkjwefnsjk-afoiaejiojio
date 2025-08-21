//Falcon-180B DATASET v1.0 Category: Task Scheduler ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <sched.h>
#include <time.h>

#define MAX_THREADS 10
#define MAX_PRIORITY 99
#define WAIT_TIME 1

typedef struct {
    int id;
    int priority;
    char name[10];
} thread_t;

void *runner(void *param);

int main() {
    int i;
    pthread_t threads[MAX_THREADS];
    thread_t threads_data[MAX_THREADS];

    for (i = 0; i < MAX_THREADS; i++) {
        threads_data[i].id = i;
        threads_data[i].priority = i;
        sprintf(threads_data[i].name, "Thread %d", i);

        pthread_create(&threads[i], NULL, runner, &threads_data[i]);
        printf("Thread %d created with priority %d\n", i, threads_data[i].priority);
    }

    for (i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}

void *runner(void *param) {
    thread_t *data = param;
    int id = data->id;
    int priority = data->priority;
    char *name = data->name;

    printf("Thread %d started with priority %d\n", id, priority);

    while (1) {
        printf("Thread %s is running with priority %d\n", name, priority);
        sleep(WAIT_TIME);
    }

    return NULL;
}