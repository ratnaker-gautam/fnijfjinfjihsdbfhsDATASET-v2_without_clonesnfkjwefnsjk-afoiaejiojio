//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

#define MAX_THREADS 10
#define MAX_REQUESTS 1000

// Mutex for critical section
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

// Condition variable for thread synchronization
pthread_cond_t cond = PTHREAD_COND_INITIALIZER;

// Array to store requests
char requests[MAX_REQUESTS][100];
int num_requests = 0;

// Function to handle requests
void *handle_requests(void *arg) {
    int i;
    for (i = 0; i < num_requests; i++) {
        printf("Request %d: %s\n", i, requests[i]);
    }
    return NULL;
}

// Function to add a request
void add_request(char *request) {
    pthread_mutex_lock(&mutex);
    if (num_requests >= MAX_REQUESTS) {
        printf("Error: Maximum number of requests reached.\n");
        pthread_mutex_unlock(&mutex);
        return;
    }
    strcpy(requests[num_requests], request);
    num_requests++;
    pthread_mutex_unlock(&mutex);
}

// Function to create threads
void create_threads() {
    int i;
    pthread_t threads[MAX_THREADS];
    for (i = 0; i < MAX_THREADS; i++) {
        pthread_create(&threads[i], NULL, handle_requests, NULL);
    }
    for (i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }
}

int main() {
    int i;
    for (i = 0; i < 10; i++) {
        char request[100] = "Request ";
        sprintf(request, "Request %d", i);
        add_request(request);
    }
    create_threads();
    return 0;
}