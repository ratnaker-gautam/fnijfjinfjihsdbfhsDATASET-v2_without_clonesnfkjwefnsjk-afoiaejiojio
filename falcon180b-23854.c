//Falcon-180B DATASET v1.0 Category: Threading Library Implementation ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// Mutex for critical section
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

// Condition variable for synchronization
pthread_cond_t cond = PTHREAD_COND_INITIALIZER;

// Flag to indicate if Romeo should wait for Juliet
int romeo_wait = 1;

// Function called by Romeo thread
void* romeo(void* arg) {
    char* name = (char*) arg;

    printf("Romeo: Hello, my love %s!\n", name);

    // Lock mutex before waiting on condition variable
    pthread_mutex_lock(&mutex);

    // Wait for Juliet to arrive
    while (romeo_wait) {
        printf("Romeo: Waiting for Juliet...\n");
        pthread_cond_wait(&cond, &mutex);
    }

    printf("Romeo: Juliet has arrived!\n");

    // Unlock mutex after waiting on condition variable
    pthread_mutex_unlock(&mutex);

    return NULL;
}

// Function called by Juliet thread
void* juliet(void* arg) {
    char* name = (char*) arg;

    printf("Juliet: Hello, my dear %s!\n", name);

    // Lock mutex before signaling condition variable
    pthread_mutex_lock(&mutex);

    // Signal Romeo that Juliet has arrived
    romeo_wait = 0;
    printf("Juliet: Signaling Romeo...\n");
    pthread_cond_signal(&cond);

    // Unlock mutex after signaling condition variable
    pthread_mutex_unlock(&mutex);

    return NULL;
}

int main(int argc, char** argv) {
    pthread_t thread_id[2];

    // Create Romeo and Juliet threads
    pthread_create(&thread_id[0], NULL, romeo, "Romeo");
    pthread_create(&thread_id[1], NULL, juliet, "Juliet");

    // Join Romeo and Juliet threads
    pthread_join(thread_id[0], NULL);
    pthread_join(thread_id[1], NULL);

    return 0;
}