//Falcon-180B DATASET v1.0 Category: Threading Library Implementation ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define MAX_THREADS 10

typedef struct {
    int id;
    char name[20];
    int priority;
} Thread;

void *run(void *arg) {
    Thread *thread = (Thread *) arg;
    printf("Thread %d (%s) started with priority %d\n", thread->id, thread->name, thread->priority);
    sleep(thread->priority);
    printf("Thread %d (%s) finished\n", thread->id, thread->name);
    return NULL;
}

int main() {
    pthread_t threads[MAX_THREADS];
    int i, ret;
    Thread threads_data[MAX_THREADS] = {
        {1, "Alice", 1},
        {2, "Bob", 2},
        {3, "Charlie", 3},
        {4, "David", 4},
        {5, "Eve", 5},
        {6, "Frank", 6},
        {7, "Grace", 7},
        {8, "Harry", 8},
        {9, "Ivy", 9},
        {10, "Jack", 10}
    };

    for (i = 0; i < MAX_THREADS; i++) {
        ret = pthread_create(&threads[i], NULL, run, &threads_data[i]);
        if (ret!= 0) {
            printf("Error creating thread %d: %s\n", i + 1, strerror(ret));
            exit(1);
        }
    }

    for (i = 0; i < MAX_THREADS; i++) {
        ret = pthread_join(threads[i], NULL);
        if (ret!= 0) {
            printf("Error joining thread %d: %s\n", i + 1, strerror(ret));
            exit(1);
        }
    }

    printf("All threads finished\n");
    return 0;
}