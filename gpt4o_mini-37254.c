//GPT-4o-mini DATASET v1.0 Category: System event logger ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <stdarg.h>
#include <pthread.h>

#define LOG_FILE "event_log.txt"
#define MAX_EVENT_LENGTH 256

typedef enum {
    LOG_INFO,
    LOG_WARNING,
    LOG_ERROR
} LogLevel;

typedef struct {
    LogLevel level;
    char message[MAX_EVENT_LENGTH];
    time_t timestamp;
} LogEvent;

pthread_mutex_t log_mutex;

void log_event(LogLevel level, const char *format, ...) {
    va_list args;
    va_start(args, format);
    
    LogEvent event;
    event.level = level;
    event.timestamp = time(NULL);
    
    vsnprintf(event.message, MAX_EVENT_LENGTH, format, args);
    
    pthread_mutex_lock(&log_mutex);
    
    FILE *file = fopen(LOG_FILE, "a");
    if (file != NULL) {
        char *level_string;
        switch (event.level) {
            case LOG_INFO: 
                level_string = "INFO"; break;
            case LOG_WARNING: 
                level_string = "WARNING"; break;
            case LOG_ERROR:
                level_string = "ERROR"; break;
            default: 
                level_string = "UNKNOWN"; break;
        }
        
        fprintf(file, "[%s] [%s] %s\n", ctime(&event.timestamp), level_string, event.message);
        fclose(file);
    } else {
        perror("Unable to open log file");
    }

    pthread_mutex_unlock(&log_mutex);
    va_end(args);
}

void* simulate_event_generation(void* arg) {
    int id = *((int *)arg);
    for (int i = 0; i < 5; i++) {
        log_event(LOG_INFO, "Thread %d: This is an informational log number %d", id, i+1);
        sleep(1);
    }
    return NULL;
}

void* simulate_error_generation(void* arg) {
    int id = *((int *)arg);
    for (int i = 0; i < 3; i++) {
        log_event(LOG_ERROR, "Thread %d: An error occurred at iteration %d", id, i+1);
        sleep(2);
    }
    return NULL;
}

void* simulate_warning_generation(void* arg) {
    int id = *((int *)arg);
    for (int i = 0; i < 2; i++) {
        log_event(LOG_WARNING, "Thread %d: Warning issued at checkpoint %d", id, i+1);
        sleep(3);
    }
    return NULL;
}

int main() {
    pthread_t info_threads[2], error_thread, warning_thread;
    int thread_ids[2] = {1, 2};

    // Initialize mutex
    pthread_mutex_init(&log_mutex, NULL);

    // Create threads for generating logs
    for (int i = 0; i < 2; i++) {
        pthread_create(&info_threads[i], NULL, simulate_event_generation, &thread_ids[i]);
    }
    
    pthread_create(&error_thread, NULL, simulate_error_generation, &thread_ids[0]);
    pthread_create(&warning_thread, NULL, simulate_warning_generation, &thread_ids[1]);

    // Wait for all threads to complete
    for (int i = 0; i < 2; i++) {
        pthread_join(info_threads[i], NULL);
    }
    
    pthread_join(error_thread, NULL);
    pthread_join(warning_thread, NULL);

    // Cleanup
    pthread_mutex_destroy(&log_mutex);

    return 0;
}