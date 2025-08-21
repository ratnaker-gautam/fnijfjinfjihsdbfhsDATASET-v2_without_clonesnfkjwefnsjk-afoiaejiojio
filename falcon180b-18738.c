//Falcon-180B DATASET v1.0 Category: System event logger ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define LOG_FILE "event_log.txt"
#define MAX_LOG_ENTRIES 100
#define MAX_LOG_ENTRY_LENGTH 1024

typedef struct {
    char event_type[32];
    char message[MAX_LOG_ENTRY_LENGTH];
    time_t timestamp;
} LogEntry;

FILE *log_file;

void init_logger() {
    log_file = fopen(LOG_FILE, "a");
    if (log_file == NULL) {
        printf("Error opening log file\n");
        exit(1);
    }
}

void log_event(char *event_type, char *message) {
    LogEntry entry;
    strncpy(entry.event_type, event_type, sizeof(entry.event_type));
    strncpy(entry.message, message, sizeof(entry.message));
    entry.timestamp = time(NULL);

    fprintf(log_file, "%s - %s\n", entry.event_type, entry.message);
    fflush(log_file);
}

int main() {
    init_logger();

    log_event("System started", "Logger initialized");

    // Example events
    log_event("User login", "John Doe logged in");
    log_event("File operation", "File deleted: /path/to/file.txt");
    log_event("Database query", "SELECT * FROM users WHERE id = 123");

    // Cleanup
    fclose(log_file);

    return 0;
}