//Falcon-180B DATASET v1.0 Category: System event logger ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_LOG_SIZE 1000000
#define MAX_LOG_ENTRY_SIZE 1024

// Log entry structure
typedef struct {
    time_t timestamp;
    char message[MAX_LOG_ENTRY_SIZE];
} LogEntry;

// Log file structure
typedef struct {
    FILE *file;
    int current_size;
    int max_size;
} LogFile;

// Function to initialize the log file
void log_init(LogFile *log, const char *filename) {
    log->file = fopen(filename, "a");
    if (log->file == NULL) {
        printf("Error: could not open log file '%s'\n", filename);
        exit(1);
    }
    log->current_size = 0;
    log->max_size = MAX_LOG_SIZE;
}

// Function to write a log entry
void log_write(LogFile *log, const char *message) {
    LogEntry entry;
    strncpy(entry.message, message, MAX_LOG_ENTRY_SIZE - 1);
    entry.message[MAX_LOG_ENTRY_SIZE - 1] = '\0';
    entry.timestamp = time(NULL);

    fwrite(&entry, sizeof(LogEntry), 1, log->file);
    log->current_size += sizeof(LogEntry);

    if (log->current_size >= log->max_size) {
        printf("Warning: log file size limit reached, truncating entries\n");
        ftruncate(fileno(log->file), 0);
        log->current_size = 0;
    }
}

// Function to close the log file
void log_close(LogFile *log) {
    fclose(log->file);
}

int main() {
    // Initialize the log file
    LogFile log;
    log_init(&log, "example.log");

    // Write some log entries
    log_write(&log, "Program started");
    log_write(&log, "Initializing variables");
    log_write(&log, "Opening database connection");

    // Close the log file
    log_close(&log);

    return 0;
}