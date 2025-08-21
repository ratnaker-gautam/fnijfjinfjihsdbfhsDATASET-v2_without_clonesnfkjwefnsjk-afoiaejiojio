//Falcon-180B DATASET v1.0 Category: Subnet Calculator ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_THREADS 4

struct arg_struct {
    int thread_id;
    int *shared_array;
};

void *runner(void *arg) {
    struct arg_struct *data = (struct arg_struct *) arg;
    int *shared_array = data->shared_array;
    int thread_id = data->thread_id;

    for (int i = 0; i < 10; i++) {
        shared_array[thread_id * 10 + i] = thread_id * 10 + i;
    }

    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    int shared_array[NUM_THREADS * 10];
    int i, rc;
    struct arg_struct arg;

    for (i = 0; i < NUM_THREADS; i++) {
        arg.thread_id = i;
        arg.shared_array = shared_array;
        rc = pthread_create(&threads[i], NULL, runner, (void *)&arg);
        if (rc) {
            printf("Error: unable to create thread, %d\n", rc);
            exit(-1);
        }
    }

    for (i = 0; i < NUM_THREADS; i++) {
        rc = pthread_join(threads[i], NULL);
        if (rc) {
            printf("Error: unable to join thread, %d\n", rc);
            exit(-1);
        }
    }

    for (i = 0; i < NUM_THREADS * 10; i++) {
        printf("%d ", shared_array[i]);
    }

    return 0;
}