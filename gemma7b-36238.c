//Gemma-7B DATASET v1.0 Category: System event logger ; Style: grateful
#include <stdio.h>
#include <time.h>
#include <unistd.h>

#define MAX_LOG_SIZE 1024

typedef struct LogEntry {
    char message[MAX_LOG_SIZE];
    time_t timestamp;
} LogEntry;

LogEntry log_entries[100];

void log_event(char *message) {
    LogEntry new_entry;
    time_t now = time(NULL);

    new_entry.timestamp = now;
    strncpy(new_entry.message, message, MAX_LOG_SIZE - 1);

    // Append the new entry to the log
    log_entries[log_entries[0].timestamp] = new_entry;

    // Rotate the log if necessary
    if (log_entries[0].timestamp >= 100) {
        rotate_log();
    }
}

void rotate_log() {
    // Move the old log entries to a new file
    FILE *old_log = fopen("log.old", "w");
    for (int i = 0; i < log_entries[0].timestamp; i++) {
        fprintf(old_log, "%s: %s\n", log_entries[i].timestamp, log_entries[i].message);
    }
    fclose(old_log);

    // Clear the log entries
    memset(log_entries, 0, sizeof(log_entries));

    // Create a new log file
    FILE *new_log = fopen("log.txt", "w");
    fclose(new_log);
}

int main() {
    log_event("Hello, world!");
    log_event("This is a test event.");

    sleep(1);

    log_event("Another event!");

    return 0;
}