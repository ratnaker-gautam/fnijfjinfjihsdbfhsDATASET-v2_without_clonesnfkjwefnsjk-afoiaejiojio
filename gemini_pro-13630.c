//GEMINI-pro DATASET v1.0 Category: System event logger ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <syslog.h>

// Shared memory
pthread_mutex_t mutex;
int log_count = 0;

// Thread function
void *thread_function(void *arg) {
    // Get the thread ID
    int tid = (int) arg;

    // Loop 10 times
    for (int i = 0; i < 10; i++) {
        // Lock the mutex
        pthread_mutex_lock(&mutex);

        // Log a message to syslog
        syslog(LOG_INFO, "Thread %d: Message %d", tid, log_count++);

        // Unlock the mutex
        pthread_mutex_unlock(&mutex);
    }

    return NULL;
}

int main() {
    // Open the syslog connection
    openlog("event_logger", LOG_PID | LOG_CONS, LOG_USER);

    // Initialize the mutex
    pthread_mutex_init(&mutex, NULL);

    // Create 10 threads
    pthread_t threads[10];
    for (int i = 0; i < 10; i++) {
        pthread_create(&threads[i], NULL, thread_function, (void *) i);
    }

    // Join the threads
    for (int i = 0; i < 10; i++) {
        pthread_join(threads[i], NULL);
    }

    // Close the syslog connection
    closelog();

    return 0;
}