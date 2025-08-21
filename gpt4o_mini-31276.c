//GPT-4o-mini DATASET v1.0 Category: System event logger ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <pthread.h>

#define LOG_FILE "event_log.txt"
#define MAX_EVENT_LENGTH 256
#define MAX_EVENTS 100

typedef enum {
    INFO,
    WARNING,
    ERROR
} LogLevel;

const char* log_level_strings[] = {
    "INFO",
    "WARNING",
    "ERROR"
};

typedef struct {
    char message[MAX_EVENT_LENGTH];
    LogLevel level;
    time_t timestamp;
} LogEvent;

LogEvent event_log[MAX_EVENTS];
int event_count = 0;
pthread_mutex_t log_mutex;

void initialize_logger() {
    if (pthread_mutex_init(&log_mutex, NULL) != 0) {
        fprintf(stderr, "Failed to initialize mutex\n");
        exit(EXIT_FAILURE);
    }
}

void cleanup_logger() {
    pthread_mutex_destroy(&log_mutex);
}

void log_event(LogLevel level, const char* message) {
    pthread_mutex_lock(&log_mutex);
    
    if (event_count < MAX_EVENTS) {
        LogEvent new_event;
        strncpy(new_event.message, message, MAX_EVENT_LENGTH);
        new_event.level = level;
        new_event.timestamp = time(NULL);
        
        event_log[event_count++] = new_event;
    } else {
        fprintf(stderr, "Event log is full, cannot log more events\n");
    }

    pthread_mutex_unlock(&log_mutex);
}

void write_log_to_file() {
    FILE *file = fopen(LOG_FILE, "a");
    if (file == NULL) {
        fprintf(stderr, "Could not open log file: %s\n", LOG_FILE);
        return;
    }

    pthread_mutex_lock(&log_mutex);

    for (int i = 0; i < event_count; i++) {
        char time_buffer[20];
        struct tm *tm_info = localtime(&event_log[i].timestamp);
        strftime(time_buffer, sizeof(time_buffer), "%Y-%m-%d %H:%M:%S", tm_info);
        
        fprintf(file, "%s [%s] %s\n", time_buffer, log_level_strings[event_log[i].level], event_log[i].message);
    }

    pthread_mutex_unlock(&log_mutex);
    fclose(file);
}

void simulate_events() {
    log_event(INFO, "System initialized successfully.");
    log_event(WARNING, "Low memory warning.");
    log_event(ERROR, "Failed to open database connection.");
    log_event(INFO, "User login event recorded.");
    log_event(INFO, "Data processed successfully.");
    log_event(ERROR, "File not found during operation.");
}

int main() {
    initialize_logger();
    simulate_events();

    // Write events to file and clean up
    write_log_to_file();
    cleanup_logger();

    printf("Event logging complete. Events written to %s\n", LOG_FILE);
    return 0;
}