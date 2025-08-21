//GPT-4o-mini DATASET v1.0 Category: System event logger ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LOG_ENTRIES 100
#define LOG_FILE_PATH "sherlock.log"

// Enumeration for the types of events
typedef enum {
    EVENT_INFO,
    EVENT_WARNING,
    EVENT_ERROR
} EventType;

// A struct to represent a log entry
typedef struct {
    time_t timestamp;
    EventType type;
    char message[256];
} LogEntry;

// Logger struct to handle log entries
typedef struct {
    LogEntry entries[MAX_LOG_ENTRIES];
    int count;
} Logger;

// Function prototypes
void init_logger(Logger* logger);
void log_event(Logger* logger, EventType type, const char* message);
void write_to_file(const Logger* logger);
void display_log(const Logger* logger);
const char* event_type_string(EventType type);
void time_stamp(char* buffer, size_t size);

int main() {
    Logger logger;
    init_logger(&logger);

    // A curious case of a missing artifact
    log_event(&logger, EVENT_INFO, "The case of the missing artifact has commenced.");
    log_event(&logger, EVENT_INFO, "Interviewing the art curator.");

    // Evidence suggests foul play
    log_event(&logger, EVENT_WARNING, "Strange footprints were found near the gallery.");
    log_event(&logger, EVENT_ERROR, "The curator has gone missing!");

    // Solving the mystery
    log_event(&logger, EVENT_INFO, "Gathering more clues.");
    log_event(&logger, EVENT_INFO, "Asking the local constable about any suspicious activities.");
    
    // The resolution
    log_event(&logger, EVENT_INFO, "The mystery has been solved, the curator was found.");
    log_event(&logger, EVENT_INFO, "Case closed and the artifact recovered.");

    // Write the log to the file
    write_to_file(&logger);
    
    // Display logs on the console
    display_log(&logger);
    
    return 0;
}

// Initialize the logger by setting the count to 0
void init_logger(Logger* logger) {
    logger->count = 0;
}

// Record an event into the logger
void log_event(Logger* logger, EventType type, const char* message) {
    if (logger->count >= MAX_LOG_ENTRIES) {
        fprintf(stderr, "Log is full, cannot log any more events.\n");
        return;
    }
    
    LogEntry* entry = &logger->entries[logger->count++];
    entry->timestamp = time(NULL);
    entry->type = type;
    strncpy(entry->message, message, sizeof(entry->message));
}

// Write the log contents to a file
void write_to_file(const Logger* logger) {
    FILE* file = fopen(LOG_FILE_PATH, "a");
    if (!file) {
        fprintf(stderr, "Could not open log file for writing.\n");
        return;
    }

    for (int i = 0; i < logger->count; i++) {
        char time_buff[26];
        time_stamp(time_buff, sizeof(time_buff));
        LogEntry entry = logger->entries[i];
        fprintf(file, "[%s] [%s] %s\n",
                time_buff,
                event_type_string(entry.type),
                entry.message);
    }

    fclose(file);
}

// Display the log entries on the console
void display_log(const Logger* logger) {
    printf("Log Entries:\n");
    for (int i = 0; i < logger->count; i++) {
        char time_buff[26];
        time_stamp(time_buff, sizeof(time_buff));
        LogEntry entry = logger->entries[i];
        printf("[%s] [%s] %s\n",
               time_buff,
               event_type_string(entry.type),
               entry.message);
    }
}

// Convert event type to a string representation
const char* event_type_string(EventType type) {
    switch (type) {
        case EVENT_INFO: return "INFO";
        case EVENT_WARNING: return "WARNING";
        case EVENT_ERROR: return "ERROR";
        default: return "UNKNOWN";
    }
}

// Get formatted timestamp
void time_stamp(char* buffer, size_t size) {
    time_t now = time(NULL);
    struct tm* t = localtime(&now);
    strftime(buffer, size, "%Y-%m-%d %H:%M:%S", t);
}