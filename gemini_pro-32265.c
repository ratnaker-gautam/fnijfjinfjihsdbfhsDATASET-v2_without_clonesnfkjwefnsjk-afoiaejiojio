//GEMINI-pro DATASET v1.0 Category: Log analysis ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LOG_ENTRIES 100
#define MAX_LOG_ENTRY_SIZE 1024

// Structure to represent a log entry
typedef struct LogEntry {
    time_t timestamp;
    char message[MAX_LOG_ENTRY_SIZE];
} LogEntry;

// Structure to represent the log
typedef struct Log {
    int num_entries;
    LogEntry entries[MAX_LOG_ENTRIES];
} Log;

// Function to add a log entry to the log
void add_log_entry(Log *log, time_t timestamp, char *message) {
    if (log->num_entries == MAX_LOG_ENTRIES) {
        fprintf(stderr, "Error: Log is full.\n");
        return;
    }

    log->entries[log->num_entries].timestamp = timestamp;
    strcpy(log->entries[log->num_entries].message, message);
    log->num_entries++;
}

// Function to print the log
void print_log(Log *log) {
    for (int i = 0; i < log->num_entries; i++) {
        printf("%s: %s\n", ctime(&log->entries[i].timestamp), log->entries[i].message);
    }
}

// Function to search the log for a particular message
void search_log(Log *log, char *message) {
    for (int i = 0; i < log->num_entries; i++) {
        if (strstr(log->entries[i].message, message) != NULL) {
            printf("%s: %s\n", ctime(&log->entries[i].timestamp), log->entries[i].message);
        }
    }
}

// Main function
int main() {
    // Create a log
    Log log;
    log.num_entries = 0;

    // Add some log entries
    add_log_entry(&log, time(NULL), "Started program.");
    add_log_entry(&log, time(NULL), "Opened file.");
    add_log_entry(&log, time(NULL), "Wrote to file.");
    add_log_entry(&log, time(NULL), "Closed file.");
    add_log_entry(&log, time(NULL), "Finished program.");

    // Print the log
    print_log(&log);

    // Search the log for a particular message
    search_log(&log, "Opened file.");

    return 0;
}