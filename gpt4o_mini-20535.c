//GPT-4o-mini DATASET v1.0 Category: System event logger ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_EVENTS 100
#define LOG_FILE "event_log.txt"

typedef struct {
    time_t timestamp;
    char message[256];
} Event;

typedef struct {
    Event events[MAX_EVENTS];
    int count;
} EventLogger;

// Function declarations
void init_logger(EventLogger* logger);
void log_event(EventLogger* logger, const char* message);
void save_log_to_file(EventLogger* logger);
void print_log(const EventLogger* logger);
void flush_log(EventLogger* logger);

void init_logger(EventLogger* logger) {
    logger->count = 0;
    memset(logger->events, 0, sizeof(logger->events));
}

void log_event(EventLogger* logger, const char* message) {
    if (logger->count >= MAX_EVENTS) {
        fprintf(stderr, "Log is full, unable to log new event.\n");
        return;
    }

    logger->events[logger->count].timestamp = time(NULL);
    strncpy(logger->events[logger->count].message, message, sizeof(logger->events[logger->count].message) - 1);
    logger->events[logger->count].message[sizeof(logger->events[logger->count].message) - 1] = '\0'; // Null-terminate
    logger->count++;
}

void save_log_to_file(EventLogger* logger) {
    FILE* file = fopen(LOG_FILE, "a");
    if (!file) {
        fprintf(stderr, "Error opening log file for writing.\n");
        return;
    }

    for (int i = 0; i < logger->count; i++) {
        char time_buffer[26];
        struct tm* tm_info;

        tm_info = localtime(&logger->events[i].timestamp);
        strftime(time_buffer, sizeof(time_buffer), "%Y-%m-%d %H:%M:%S", tm_info);
        fprintf(file, "[%s] %s\n", time_buffer, logger->events[i].message);
    }
    fclose(file);
}

void print_log(const EventLogger* logger) {
    for (int i = 0; i < logger->count; i++) {
        char time_buffer[26];
        struct tm* tm_info;

        tm_info = localtime(&logger->events[i].timestamp);
        strftime(time_buffer, sizeof(time_buffer), "%Y-%m-%d %H:%M:%S", tm_info);
        printf("[%s] %s\n", time_buffer, logger->events[i].message);
    }
}

void flush_log(EventLogger* logger) {
    logger->count = 0; // Clear the event logger
}

int main() {
    EventLogger logger;
    init_logger(&logger);

    log_event(&logger, "Application startup");
    log_event(&logger, "User logged in");
    log_event(&logger, "Data processed");
    log_event(&logger, "User logged out");
    
    printf("Current log events:\n");
    print_log(&logger);

    save_log_to_file(&logger);
    printf("Log saved to %s\n", LOG_FILE);

    printf("Flushing logs...\n");
    flush_log(&logger);
    return 0;
}