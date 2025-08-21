//GPT-4o-mini DATASET v1.0 Category: System event logger ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <unistd.h>

#define MAX_LOGS 100
#define LOG_FILE "event_log.txt"

typedef enum {
    LOG_INFO,
    LOG_WARNING,
    LOG_ERROR
} LogLevel;

const char* log_level_to_string(LogLevel level) {
    switch (level) {
        case LOG_INFO: return "INFO";
        case LOG_WARNING: return "WARNING";
        case LOG_ERROR: return "ERROR";
        default: return "UNKNOWN";
    }
}

typedef struct {
    time_t timestamp;
    LogLevel level;
    char message[256];
} LogEntry;

LogEntry log_entries[MAX_LOGS];
int log_count = 0;

void log_event(LogLevel level, const char *message) {
    if (log_count >= MAX_LOGS) {
        fprintf(stderr, "Log limit reached. Cannot log new events.\n");
        return;
    }

    LogEntry entry;
    entry.timestamp = time(NULL);
    entry.level = level;
    strncpy(entry.message, message, sizeof(entry.message) - 1);
    entry.message[sizeof(entry.message) - 1] = '\0'; // Ensure null termination

    log_entries[log_count++] = entry;
    
    // Save to file immediately
    FILE *file = fopen(LOG_FILE, "a");
    if (file) {
        fprintf(file, "[%s] [%s] %s\n",
                ctime(&entry.timestamp), log_level_to_string(level), entry.message);
        fclose(file);
    } else {
        fprintf(stderr, "Could not open log file for writing.\n");
    }
}

void display_logs() {
    printf("Displaying last %d logs:\n", log_count);
    for (int i = 0; i < log_count; ++i) {
        printf("[%s] [%s] %s\n", ctime(&log_entries[i].timestamp),
               log_level_to_string(log_entries[i].level), log_entries[i].message);
    }
}

void simulate_events() {
    log_event(LOG_INFO, "System Startup");
    sleep(1);
    log_event(LOG_INFO, "User logged in");
    sleep(2);
    log_event(LOG_WARNING, "Low disk space");
    sleep(1);
    log_event(LOG_ERROR, "File not found");
    sleep(1);
    log_event(LOG_INFO, "User logged out");
}

int main() {
    printf("Starting Event Logger...\n");

    // Simulate some events
    simulate_events();

    // Display logged events
    display_logs();

    return 0;
}