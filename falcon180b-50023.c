//Falcon-180B DATASET v1.0 Category: Threading Library Implementation ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_THREADS 5

int shared_data = 0;

void* thread_func(void* arg) {
    int i;
    for (i = 0; i < 10; i++) {
        shared_data++;
        printf("Thread %d incremented shared_data to %d\n", *(int*)arg, shared_data);
        sleep(1);
    }
    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    int i, rc;
    int ids[NUM_THREADS];

    srand(time(NULL));
    ids[0] = rand() % 100;
    for (i = 1; i < NUM_THREADS; i++) {
        do {
            ids[i] = rand() % 100;
        } while (ids[i] == ids[i-1]);
    }

    for (i = 0; i < NUM_THREADS; i++) {
        rc = pthread_create(&threads[i], NULL, thread_func, (void*)&ids[i]);
        if (rc) {
            printf("Error: unable to create thread, %d\n", rc);
            exit(-1);
        }
    }

    for (i = 0; i < NUM_THREADS; i++) {
        rc = pthread_join(threads[i], NULL);
        if (rc) {
            printf("Error: unable to join with thread, %d\n", rc);
            exit(-1);
        }
    }

    printf("All threads have finished execution\n");

    return 0;
}