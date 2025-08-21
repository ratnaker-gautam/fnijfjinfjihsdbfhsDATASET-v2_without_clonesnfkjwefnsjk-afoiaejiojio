//GPT-4o-mini DATASET v1.0 Category: System event logger ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define LOG_FILE "events.log"
#define LOG_BUFFER_SIZE 256
#define MAX_EVENTS 10

typedef struct {
    char message[LOG_BUFFER_SIZE];
    time_t timestamp;
} LogEvent;

typedef struct {
    LogEvent events[MAX_EVENTS];
    int count;
    pthread_mutex_t mutex;
    pthread_cond_t cond;
} Logger;

Logger logger;

void* log_events(void* arg) {
    FILE* log_file = fopen(LOG_FILE, "a");
    if (!log_file) {
        perror("Failed to open log file");
        return NULL;
    }

    while (1) {
        pthread_mutex_lock(&logger.mutex);

        while (logger.count == 0) {
            pthread_cond_wait(&logger.cond, &logger.mutex);
        }

        // Write events to log file
        for (int i = 0; i < logger.count; i++) {
            struct tm* tm_info = localtime(&logger.events[i].timestamp);
            char time_buffer[26];
            strftime(time_buffer, sizeof(time_buffer), "%Y-%m-%d %H:%M:%S", tm_info);
            fprintf(log_file, "[%s] %s\n", time_buffer, logger.events[i].message);
        }
        logger.count = 0; // Reset event count
        fflush(log_file); // Ensure all data is written

        pthread_mutex_unlock(&logger.mutex);
    }

    fclose(log_file);
    return NULL;
}

void log_event(const char* message) {
    pthread_mutex_lock(&logger.mutex);

    if (logger.count < MAX_EVENTS) {
        strncpy(logger.events[logger.count].message, message, LOG_BUFFER_SIZE);
        logger.events[logger.count].timestamp = time(NULL);
        logger.count++;
        
        pthread_cond_signal(&logger.cond); // Notify logger thread
    } else {
        printf("Log buffer full. Event dropped: %s\n", message);
    }

    pthread_mutex_unlock(&logger.mutex);
}

int main() {
    pthread_t logger_thread;

    // Initialize logger
    logger.count = 0;
    pthread_mutex_init(&logger.mutex, NULL);
    pthread_cond_init(&logger.cond, NULL);

    // Start logger thread
    pthread_create(&logger_thread, NULL, log_events, NULL);
  
    // Simulate generating log events asynchronously
    char buffer[LOG_BUFFER_SIZE];
    for (int i = 0; i < 50; i++) {
        snprintf(buffer, LOG_BUFFER_SIZE, "Event number %d", i + 1);
        log_event(buffer);
        sleep(1); // Simulate some processing time
    }

    // Allow logger to finish processing before exiting
    pthread_mutex_lock(&logger.mutex);
    logger.count = 0; // Indicate no more events to log
    pthread_cond_signal(&logger.cond); // Wake up logger if waiting
    pthread_mutex_unlock(&logger.mutex);

    // Cleanup
    pthread_join(logger_thread, NULL);
    pthread_mutex_destroy(&logger.mutex);
    pthread_cond_destroy(&logger.cond);
    
    return 0;
}