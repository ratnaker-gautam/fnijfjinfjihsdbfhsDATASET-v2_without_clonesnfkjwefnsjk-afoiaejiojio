//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>

#define MAX_THREADS 10
#define MAX_REQUESTS 1000
#define MAX_RESPONSES 1000

typedef struct {
    int id;
    int request_id;
    int response_id;
} thread_data_t;

sem_t request_sem;
sem_t response_sem;

void *thread_function(void *arg) {
    thread_data_t *data = arg;
    int request_id = data->request_id;
    int response_id = data->response_id;

    sem_wait(&request_sem);
    printf("Thread %d processing request %d\n", data->id, request_id);
    usleep(100000);
    printf("Thread %d finished processing request %d\n", data->id, request_id);
    sem_post(&response_sem);

    return NULL;
}

int main() {
    pthread_t threads[MAX_THREADS];
    thread_data_t data[MAX_THREADS];
    int i;

    sem_init(&request_sem, 0, 0);
    sem_init(&response_sem, 0, 0);

    for (i = 0; i < MAX_THREADS; i++) {
        data[i].id = i;
        pthread_create(&threads[i], NULL, thread_function, &data[i]);
    }

    for (i = 0; i < MAX_REQUESTS; i++) {
        sem_wait(&response_sem);
        printf("Request %d completed\n", i);
    }

    for (i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}