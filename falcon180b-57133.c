//Falcon-180B DATASET v1.0 Category: Threading Library Implementation ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <time.h>

#define MAX_THREADS 10
#define MAX_REQUESTS 1000

typedef struct {
    int id;
    int request;
} request_t;

sem_t mutex;
sem_t requests[MAX_THREADS];

void init_mutex() {
    sem_init(&mutex, 0, 1);
    for (int i = 0; i < MAX_THREADS; i++) {
        sem_init(&requests[i], 0, 0);
    }
}

void destroy_mutex() {
    sem_destroy(&mutex);
    for (int i = 0; i < MAX_THREADS; i++) {
        sem_destroy(&requests[i]);
    }
}

void *knight(void *arg) {
    request_t *request = arg;
    int id = request->id;
    int request_num = request->request;

    printf("Knight %d has been assigned request %d\n", id, request_num);

    sem_wait(&requests[id]);
    sem_wait(&mutex);

    printf("Knight %d is processing request %d\n", id, request_num);
    sleep(1);

    sem_post(&mutex);
    sem_post(&requests[id]);
}

int main() {
    pthread_t threads[MAX_THREADS];
    request_t requests[MAX_REQUESTS];

    init_mutex();

    int num_requests = 0;
    for (int i = 0; i < MAX_REQUESTS; i++) {
        if (num_requests >= MAX_THREADS) break;

        int id = rand() % MAX_THREADS;
        while (requests[id].id!= -1) {
            id = rand() % MAX_THREADS;
        }

        requests[id].id = i;
        requests[id].request = i;

        pthread_create(&threads[i], NULL, knight, &requests[id]);
        num_requests++;
    }

    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    destroy_mutex();

    return 0;
}