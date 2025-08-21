//Falcon-180B DATASET v1.0 Category: Educational ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <pthread.h>

#define NUM_THREADS 5
#define MAX_NUM_REQUESTS 10

struct request {
    int id;
    int status;
};

void *process_request(void *arg) {
    struct request *req = (struct request *) arg;
    int id = req->id;
    int status = req->status;

    printf("Processing request %d with status %d\n", id, status);

    if (status == 0) {
        printf("Request %d completed successfully\n", id);
    } else {
        printf("Request %d failed\n", id);
    }

    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    struct request requests[MAX_NUM_REQUESTS];
    int num_requests = 0;
    int i, j;

    srand(time(NULL));

    for (i = 0; i < MAX_NUM_REQUESTS; i++) {
        requests[i].id = i + 1;
        requests[i].status = rand() % 2;
        num_requests++;
    }

    for (i = 0; i < NUM_THREADS; i++) {
        for (j = 0; j < num_requests; j++) {
            pthread_create(&threads[i], NULL, process_request, &requests[j]);
        }
    }

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}