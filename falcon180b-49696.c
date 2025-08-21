//Falcon-180B DATASET v1.0 Category: Threading Library Implementation ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_THREADS 5
#define STACK_SIZE (1024 * 1024)

typedef struct {
    int id;
    pthread_t thread;
    pthread_mutex_t mutex;
    pthread_cond_t cond;
} thread_data_t;

void *thread_func(void *arg) {
    thread_data_t *data = (thread_data_t *) arg;
    int id = data->id;

    printf("Thread %d started.\n", id);
    pthread_mutex_lock(&data->mutex);
    pthread_cond_wait(&data->cond, &data->mutex);
    printf("Thread %d finished.\n", id);
    pthread_mutex_unlock(&data->mutex);

    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    thread_data_t data[NUM_THREADS];

    for (int i = 0; i < NUM_THREADS; i++) {
        data[i].id = i;
        pthread_mutex_init(&data[i].mutex, NULL);
        pthread_cond_init(&data[i].cond, NULL);

        int rc = pthread_create(&threads[i], NULL, thread_func, &data[i]);
        if (rc) {
            printf("Error: unable to create thread, %d\n", rc);
            exit(-1);
        }
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_mutex_lock(&data[i].mutex);
        pthread_cond_signal(&data[i].cond);
        pthread_mutex_unlock(&data[i].mutex);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
        pthread_mutex_destroy(&data[i].mutex);
        pthread_cond_destroy(&data[i].cond);
    }

    return 0;
}