//GPT-4o-mini DATASET v1.0 Category: System event logger ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <pthread.h>
#include <syslog.h>

#define MAX_LOG_LINE 256
#define LOG_FILE "event_log.txt"
#define NUM_THREADS 5

pthread_mutex_t log_mutex = PTHREAD_MUTEX_INITIALIZER;

void log_event(const char *event) {
    pthread_mutex_lock(&log_mutex);

    FILE *file = fopen(LOG_FILE, "a");
    if (file == NULL) {
        syslog(LOG_ERR, "Failed to open log file");
        pthread_mutex_unlock(&log_mutex);
        return;
    }

    // Get current time
    time_t now = time(NULL);
    struct tm *tm_now = localtime(&now);
    char time_str[20];
    strftime(time_str, sizeof(time_str), "%Y-%m-%d %H:%M:%S", tm_now);
    
    fprintf(file, "[%s] %s\n", time_str, event);
    fclose(file);

    pthread_mutex_unlock(&log_mutex);
}

void *worker_function(void *arg) {
    int thread_id = *((int *)arg);
    char log_message[MAX_LOG_LINE];

    for (int i = 0; i < 5; ++i) {
        snprintf(log_message, sizeof(log_message), "Thread %d: Event %d occurred", thread_id, i + 1);
        log_event(log_message);
        // Simulate random sleep time
        usleep(rand() % 1000000);
    }

    return NULL;
}

void initialize_logging_system() {
    // Open syslog for system logging
    openlog("EventLogger", LOG_PID | LOG_CONS, LOG_USER);
    syslog(LOG_INFO, "Logging system initialized");
}

void cleanup_logging_system() {
    syslog(LOG_INFO, "Logging system shutting down");
    closelog();
}

int main(int argc, char *argv[]) {
    initialize_logging_system();

    pthread_t threads[NUM_THREADS];
    int thread_ids[NUM_THREADS];
    
    // Create worker threads
    for (int i = 0; i < NUM_THREADS; ++i) {
        thread_ids[i] = i + 1; // Assign thread IDs
        if (pthread_create(&threads[i], NULL, worker_function, (void *)&thread_ids[i]) != 0) {
            syslog(LOG_ERR, "Error creating thread %d", i + 1);
            cleanup_logging_system();
            exit(EXIT_FAILURE);
        }
    }

    // Wait for all threads to finish
    for (int i = 0; i < NUM_THREADS; ++i) {
        pthread_join(threads[i], NULL);
    }

    cleanup_logging_system();
    pthread_mutex_destroy(&log_mutex);
    
    return EXIT_SUCCESS;
}