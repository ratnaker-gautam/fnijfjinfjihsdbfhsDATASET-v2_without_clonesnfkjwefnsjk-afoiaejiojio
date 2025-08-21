//GEMINI-pro DATASET v1.0 Category: System event logger ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <syslog.h>

// Define the maximum number of log events that can be queued.
#define MAX_LOG_EVENTS 100

// Define the size of the log event buffer.
#define LOG_EVENT_BUFFER_SIZE 512

// Define the log event structure.
typedef struct log_event {
    int severity;
    char message[LOG_EVENT_BUFFER_SIZE];
} log_event;

// Define the log queue.
log_event log_queue[MAX_LOG_EVENTS];

// Define the log queue mutex.
pthread_mutex_t log_queue_mutex = PTHREAD_MUTEX_INITIALIZER;

// Define the log queue condition variable.
pthread_cond_t log_queue_cond = PTHREAD_COND_INITIALIZER;

// Define the logger thread.
pthread_t logger_thread;

// Define the logger thread function.
void *logger_thread_function(void *args) {
    while (1) {
        // Lock the log queue mutex.
        pthread_mutex_lock(&log_queue_mutex);

        // Wait for a log event to be available.
        pthread_cond_wait(&log_queue_cond, &log_queue_mutex);

        // Get the next log event from the queue.
        log_event event = log_queue[0];

        // Unlock the log queue mutex.
        pthread_mutex_unlock(&log_queue_mutex);

        // Log the event.
        syslog(event.severity, "%s", event.message);
    }

    return NULL;
}

// Define the main function.
int main(int argc, char **argv) {
    // Create the logger thread.
    pthread_create(&logger_thread, NULL, logger_thread_function, NULL);

    // Log a message.
    log_event event;
    event.severity = LOG_INFO;
    snprintf(event.message, LOG_EVENT_BUFFER_SIZE, "This is a log message.");

    // Lock the log queue mutex.
    pthread_mutex_lock(&log_queue_mutex);

    // Add the event to the queue.
    log_queue[0] = event;

    // Signal the log queue condition variable.
    pthread_cond_signal(&log_queue_cond);

    // Unlock the log queue mutex.
    pthread_mutex_unlock(&log_queue_mutex);

    // Wait for the logger thread to finish.
    pthread_join(logger_thread, NULL);

    return 0;
}