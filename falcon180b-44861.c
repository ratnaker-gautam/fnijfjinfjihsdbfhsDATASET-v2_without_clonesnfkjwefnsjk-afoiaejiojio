//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_THREADS 16
#define MAX_REQUESTS 1000000
#define MAX_REQUEST_SIZE 1024

typedef struct request {
    char *data;
    int size;
    int id;
} request_t;

typedef struct thread_data {
    int thread_id;
    int num_requests;
    request_t *requests;
} thread_data_t;

void *thread_func(void *arg) {
    thread_data_t *data = (thread_data_t *) arg;

    for (int i = 0; i < data->num_requests; i++) {
        request_t *request = &data->requests[i];
        printf("Thread %d processing request %d with size %d\n", data->thread_id, request->id, request->size);
        // Simulate some work
        for (int j = 0; j < request->size; j++) {
            request->data[j] = (char) ('A' + (i * j) % 26);
        }
    }

    return NULL;
}

int main() {
    srand(time(NULL));

    int num_threads = MAX_THREADS;
    int num_requests = MAX_REQUESTS;

    thread_data_t *data = malloc(sizeof(thread_data_t) * num_threads);

    for (int i = 0; i < num_threads; i++) {
        data[i].thread_id = i;
        data[i].num_requests = num_requests / num_threads;
        data[i].requests = malloc(sizeof(request_t) * data[i].num_requests);

        for (int j = 0; j < data[i].num_requests; j++) {
            data[i].requests[j].id = j;
            data[i].requests[j].size = rand() % MAX_REQUEST_SIZE + 1;
            data[i].requests[j].data = malloc(data[i].requests[j].size);
        }
    }

    pthread_t threads[num_threads];

    for (int i = 0; i < num_threads; i++) {
        pthread_create(&threads[i], NULL, thread_func, &data[i]);
    }

    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    for (int i = 0; i < num_threads; i++) {
        for (int j = 0; j < data[i].num_requests; j++) {
            free(data[i].requests[j].data);
        }
        free(data[i].requests);
    }
    free(data);

    return 0;
}