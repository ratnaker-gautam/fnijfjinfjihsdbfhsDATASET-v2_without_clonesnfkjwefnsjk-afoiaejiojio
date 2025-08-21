//GPT-4o-mini DATASET v1.0 Category: System event logger ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_LOG_ENTRIES 100
#define LOG_FILE "event_log.txt"

typedef struct {
    time_t timestamp; 
    char event[256];  
} LogEntry;

typedef struct {
    LogEntry entries[MAX_LOG_ENTRIES]; 
    int count;                         
} EventLogger;

void init_logger(EventLogger *logger) {
    logger->count = 0;
    FILE *file = fopen(LOG_FILE, "w");
    if (file) {
        fprintf(file, "Event Log Initialized:\n");
        fclose(file);
    }
}

void log_event(EventLogger *logger, const char *event_detail) {
    if (logger->count < MAX_LOG_ENTRIES) {
        LogEntry *entry = &logger->entries[logger->count];
        entry->timestamp = time(NULL);
        strncpy(entry->event, event_detail, sizeof(entry->event) - 1);
        entry->event[sizeof(entry->event) - 1] = '\0'; 
        logger->count++;

        FILE *file = fopen(LOG_FILE, "a");
        if (file) {
            fprintf(file, "Timestamp: %ld, Event: %s\n", entry->timestamp, entry->event);
            fclose(file);
        }
    } else {
        printf("Log capacity reached! Cannot log more events.\n");
    }
}

void print_logs(const EventLogger *logger) {
    printf("----- Event Log -----\n");
    for (int i = 0; i < logger->count; i++) {
        printf("Event %d: [%ld] %s\n", i + 1, logger->entries[i].timestamp, logger->entries[i].event);
    }
    printf("---------------------\n");
}

void cleanup_logger(EventLogger *logger) {
    FILE *file = fopen(LOG_FILE, "a");
    if (file) {
        fprintf(file, "Event Log Closed. Total Events: %d\n", logger->count);
        fclose(file);
    }
    logger->count = 0; // Reset count for future use
}

int main() {
    EventLogger logger;
    init_logger(&logger);

    log_event(&logger, "Program started.");
    log_event(&logger, "Performing calculations...");

    int a = 5, b = 10;
    int sum = a + b;

    char event_detail[256];
    snprintf(event_detail, sizeof(event_detail), "Calculated sum of %d and %d: %d", a, b, sum);
    log_event(&logger, event_detail);

    log_event(&logger, "Performing additional operations...");
    
    for (int i = 1; i <= 5; i++) {
        snprintf(event_detail, sizeof(event_detail), "Iteration: %d", i);
        log_event(&logger, event_detail);
    }

    log_event(&logger, "Program completed.");
    
    print_logs(&logger); 

    cleanup_logger(&logger);
    
    return 0;
}