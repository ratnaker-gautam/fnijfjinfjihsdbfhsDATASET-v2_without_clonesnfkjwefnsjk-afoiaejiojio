//GEMINI-pro DATASET v1.0 Category: Threading Library Implementation ; Style: paranoid
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <unistd.h>

#define NUM_THREADS 10

typedef struct thread_arg {
    int *data;
    int size;
    int tid;
} thread_arg;

void *thread_func(void *arg) {
    int i;
    thread_arg *t_arg = (thread_arg *)arg;

    for (i = 0; i < t_arg->size; i++) {
        t_arg->data[i] += t_arg->tid;
    }

    return NULL;
}

int main(void) {
    int i;
    int data[NUM_THREADS];
    pthread_t tid[NUM_THREADS];
    thread_arg t_arg[NUM_THREADS];

    // Initialize the data array
    for (i = 0; i < NUM_THREADS; i++) {
        data[i] = i;
    }

    // Create the threads
    for (i = 0; i < NUM_THREADS; i++) {
        t_arg[i].data = &data[i];
        t_arg[i].size = NUM_THREADS;
        t_arg[i].tid = i;
        if (pthread_create(&tid[i], NULL, thread_func, &t_arg[i]) != 0) {
            perror("pthread_create");
            return EXIT_FAILURE;
        }
    }

    // Wait for the threads to complete
    for (i = 0; i < NUM_THREADS; i++) {
        if (pthread_join(tid[i], NULL) != 0) {
            perror("pthread_join");
            return EXIT_FAILURE;
        }
    }

    // Print the results
    for (i = 0; i < NUM_THREADS; i++) {
        printf("data[%d] = %d\n", i, data[i]);
    }

    return EXIT_SUCCESS;
}