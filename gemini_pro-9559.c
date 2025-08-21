//GEMINI-pro DATASET v1.0 Category: Drone Remote Control ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <string.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <sys/time.h>

// Mutex to protect shared data
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

// Condition variable to wait for data to be available
pthread_cond_t cond = PTHREAD_COND_INITIALIZER;

// Shared data
int data = 0;

// Thread function
void *thread_function(void *arg)
{
    // Lock the mutex
    pthread_mutex_lock(&mutex);

    // Wait for data to be available
    while (data == 0) {
        pthread_cond_wait(&cond, &mutex);
    }

    // Unlock the mutex
    pthread_mutex_unlock(&mutex);

    // Process the data
    printf("Received data: %d\n", data);

    return NULL;
}

int main()
{
    // Create a thread
    pthread_t thread;
    pthread_create(&thread, NULL, thread_function, NULL);

    // Generate random data
    srand(time(NULL));
    data = rand() % 100;

    // Lock the mutex
    pthread_mutex_lock(&mutex);

    // Signal that data is available
    pthread_cond_signal(&cond);

    // Unlock the mutex
    pthread_mutex_unlock(&mutex);

    // Join the thread
    pthread_join(thread, NULL);

    return 0;
}