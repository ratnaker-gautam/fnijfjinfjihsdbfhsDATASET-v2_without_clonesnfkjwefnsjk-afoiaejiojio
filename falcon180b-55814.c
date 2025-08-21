//Falcon-180B DATASET v1.0 Category: Searching algorithm ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>

#define MAX_THREADS 10
#define MAX_ELEMENTS 100
#define SEARCH_VALUE 5

int arr[MAX_ELEMENTS];
int num_elements = 0;

sem_t sem;

void *search_thread(void *arg) {
    int thread_id = *(int *) arg;
    int start_index = num_elements / MAX_THREADS * thread_id;
    int end_index = (thread_id == MAX_THREADS - 1)? num_elements - 1 : (num_elements / MAX_THREADS) * (thread_id + 1) - 1;

    for (int i = start_index; i <= end_index; i++) {
        if (arr[i] == SEARCH_VALUE) {
            printf("Thread %d found search value %d at index %d\n", thread_id, SEARCH_VALUE, i);
            return NULL;
        }
    }

    printf("Thread %d did not find search value %d\n", thread_id, SEARCH_VALUE);
    return NULL;
}

int main() {
    int i;

    for (i = 0; i < MAX_ELEMENTS; i++) {
        arr[i] = rand() % 100;
    }

    num_elements = MAX_ELEMENTS;

    sem_init(&sem, 0, 0);

    pthread_t threads[MAX_THREADS];

    for (i = 0; i < MAX_THREADS; i++) {
        pthread_create(&threads[i], NULL, search_thread, (void *) &i);
    }

    for (i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    sem_destroy(&sem);

    return 0;
}