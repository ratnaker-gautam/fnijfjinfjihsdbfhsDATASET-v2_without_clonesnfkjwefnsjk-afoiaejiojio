//Falcon-180B DATASET v1.0 Category: Threading Library Implementation ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

/* Define the maximum number of threads */
#define MAX_THREADS 10

/* Define the stack size for each thread */
#define STACK_SIZE (1024 * 1024)

/* Define the mutex and condition variable */
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t cond = PTHREAD_COND_INITIALIZER;

/* Define the thread data structure */
typedef struct {
    int id;
    char name[20];
} thread_data_t;

/* Define the thread function */
void *thread_function(void *data) {
    thread_data_t *thread_data = (thread_data_t *) data;

    /* Lock the mutex */
    pthread_mutex_lock(&mutex);

    /* Print the thread name */
    printf("Thread %d: %s\n", thread_data->id, thread_data->name);

    /* Unlock the mutex */
    pthread_mutex_unlock(&mutex);

    return NULL;
}

/* Define the main function */
int main() {
    int i;
    pthread_t threads[MAX_THREADS];
    thread_data_t thread_data[MAX_THREADS];

    /* Initialize the thread data */
    for (i = 0; i < MAX_THREADS; i++) {
        sprintf(thread_data[i].name, "Thread %d", i);
        thread_data[i].id = i;
    }

    /* Create the threads */
    for (i = 0; i < MAX_THREADS; i++) {
        pthread_create(&threads[i], NULL, thread_function, &thread_data[i]);
    }

    /* Wait for the threads to finish */
    for (i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}