//Falcon-180B DATASET v1.0 Category: System administration ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <time.h>

#define NUM_THREADS 5
#define NUM_REQUESTS 10

int request_count = 0;
int response_count = 0;

sem_t request_sem;
sem_t response_sem;

void *handle_request(void *arg) {
    int id = *(int *) arg;
    printf("Thread %d handling request %d\n", id, request_count);
    sleep(1);
    request_count++;
    sem_post(&request_sem);
}

void *handle_response(void *arg) {
    int id = *(int *) arg;
    printf("Thread %d handling response %d\n", id, response_count);
    sleep(1);
    response_count++;
    sem_post(&response_sem);
}

int main() {
    int i;
    pthread_t threads[NUM_THREADS];
    int thread_ids[NUM_THREADS];

    sem_init(&request_sem, 0, 0);
    sem_init(&response_sem, 0, 0);

    for (i = 0; i < NUM_THREADS; i++) {
        thread_ids[i] = i;
        pthread_create(&threads[i], NULL, handle_request, &thread_ids[i]);
    }

    for (i = 0; i < NUM_REQUESTS; i++) {
        sem_wait(&request_sem);
        printf("Request %d completed\n", i);
    }

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    for (i = 0; i < NUM_REQUESTS; i++) {
        sem_wait(&response_sem);
        printf("Response %d completed\n", i);
    }

    return 0;
}