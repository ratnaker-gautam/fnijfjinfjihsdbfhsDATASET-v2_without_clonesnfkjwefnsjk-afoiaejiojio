//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_THREADS 4
#define NUM_REQUESTS 1000000

struct request {
    int id;
    int result;
};

void* thread_function(void* arg) {
    int thread_id = *(int*) arg;
    struct request* requests = (struct request*) malloc(NUM_REQUESTS * sizeof(struct request));

    for (int i = 0; i < NUM_REQUESTS; i++) {
        requests[i].id = i + 1;
        requests[i].result = 0;
    }

    for (int i = 0; i < NUM_REQUESTS; i++) {
        int result = process_request(requests[i].id);
        requests[i].result = result;
    }

    free(requests);
    return NULL;
}

int process_request(int request_id) {
    int result = 0;

    // Simulate CPU-bound processing
    for (int i = 0; i < 1000000; i++) {
        result += i;
    }

    return result;
}

int main() {
    pthread_t threads[NUM_THREADS];
    int thread_ids[NUM_THREADS];

    srand(time(NULL));

    for (int i = 0; i < NUM_THREADS; i++) {
        thread_ids[i] = i + 1;
        pthread_create(&threads[i], NULL, thread_function, &thread_ids[i]);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}