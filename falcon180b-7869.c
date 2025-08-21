//Falcon-180B DATASET v1.0 Category: Intrusion detection system ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

#define MAX_THREADS 10
#define MAX_REQUESTS 100

int num_threads = 0;
int num_requests = 0;

pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;

void *handle_request(void *arg) {
    char *request = (char *) arg;

    // Simulate processing the request
    sleep(1);

    // Check if the request is malicious
    if (strstr(request, "attack")) {
        printf("Malicious request detected: %s\n", request);
    } else {
        printf("Request processed: %s\n", request);
    }

    pthread_mutex_lock(&lock);
    num_requests++;
    pthread_mutex_unlock(&lock);

    return NULL;
}

int main() {
    pthread_t threads[MAX_THREADS];
    char requests[MAX_REQUESTS][100];

    // Initialize requests
    int i;
    for (i = 0; i < MAX_REQUESTS; i++) {
        sprintf(requests[i], "Request %d", i);
    }

    // Create threads
    int j;
    for (j = 0; j < MAX_THREADS; j++) {
        pthread_create(&threads[j], NULL, handle_request, (void *) requests[j]);
    }

    // Wait for threads to finish
    for (j = 0; j < MAX_THREADS; j++) {
        pthread_join(threads[j], NULL);
    }

    printf("Total requests processed: %d\n", num_requests);

    return 0;
}