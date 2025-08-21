//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>
#include <semaphore.h>
#include <math.h>

#define NUM_THREADS 4
#define NUM_REQUESTS 1000000
#define MAX_VALUE 1000000
#define THREAD_STACK_SIZE 65536

typedef struct {
    int id;
    int value;
} Request;

Request requests[NUM_REQUESTS];
int num_requests = 0;

sem_t request_sem;
sem_t response_sem;

void *thread_function(void *arg) {
    int id = *(int *) arg;
    int stack[THREAD_STACK_SIZE];

    while (1) {
        sem_wait(&request_sem);

        if (num_requests == 0) {
            break;
        }

        Request request = requests[--num_requests];

        int result = pow(request.value, 2);

        sem_post(&response_sem);

        printf("Thread %d processed request %d with result %d\n", id, request.id, result);
    }

    return NULL;
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < NUM_REQUESTS; i++) {
        requests[i].id = i + 1;
        requests[i].value = rand() % MAX_VALUE;
    }

    num_requests = NUM_REQUESTS;

    sem_init(&request_sem, 0, 0);
    sem_init(&response_sem, 0, 0);

    pthread_t threads[NUM_THREADS];

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, thread_function, (void *) &i);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}