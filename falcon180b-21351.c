//Falcon-180B DATASET v1.0 Category: Threading Library Implementation ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

/* Define the maximum number of threads that can be created */
#define MAX_THREADS 10

/* Define the structure for thread data */
typedef struct {
    int id;
    void *(*func)(void *);
    void *arg;
} thread_data_t;

/* Define the function that will be executed by each thread */
void *thread_func(void *arg) {
    int count = 0;
    char *message = (char *)arg;

    while (count < 5) {
        printf("%s %d\n", message, count);
        sleep(1);
        count++;
    }

    return NULL;
}

/* Define the main function */
int main() {
    pthread_t threads[MAX_THREADS];
    int i, rc;
    thread_data_t data[MAX_THREADS];

    /* Initialize the thread data */
    for (i = 0; i < MAX_THREADS; i++) {
        data[i].id = i;
        data[i].func = thread_func;
        data[i].arg = (void *)malloc(10);
        sprintf(data[i].arg, "Thread %d", i);
    }

    /* Create the threads */
    for (i = 0; i < MAX_THREADS; i++) {
        rc = pthread_create(&threads[i], NULL, data[i].func, data[i].arg);
        if (rc) {
            printf("Error: unable to create thread, %d\n", rc);
            exit(-1);
        }
    }

    /* Wait for the threads to finish */
    for (i = 0; i < MAX_THREADS; i++) {
        rc = pthread_join(threads[i], NULL);
        if (rc) {
            printf("Error: unable to join thread, %d\n", rc);
            exit(-1);
        }
    }

    return 0;
}