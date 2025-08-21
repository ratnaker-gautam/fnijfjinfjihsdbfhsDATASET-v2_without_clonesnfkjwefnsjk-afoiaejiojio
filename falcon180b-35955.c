//Falcon-180B DATASET v1.0 Category: System event logger ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_LOG_SIZE 1000
#define MAX_EVENT_SIZE 100

typedef struct {
    char event_type[MAX_EVENT_SIZE];
    char event_message[MAX_EVENT_SIZE];
    time_t timestamp;
} LogEntry;

typedef struct {
    LogEntry log_entries[MAX_LOG_SIZE];
    int num_entries;
} Log;

void initialize_log(Log *log) {
    log->num_entries = 0;
}

void add_entry(Log *log, char *event_type, char *event_message) {
    if (log->num_entries >= MAX_LOG_SIZE) {
        printf("Log is full. Cannot add entry.\n");
        return;
    }

    LogEntry entry;
    strncpy(entry.event_type, event_type, MAX_EVENT_SIZE);
    strncpy(entry.event_message, event_message, MAX_EVENT_SIZE);
    entry.timestamp = time(NULL);

    log->log_entries[log->num_entries] = entry;
    log->num_entries++;
}

void print_log(Log *log) {
    if (log->num_entries == 0) {
        printf("Log is empty.\n");
        return;
    }

    printf("Log:\n");
    for (int i = 0; i < log->num_entries; i++) {
        printf("Event Type: %s\n", log->log_entries[i].event_type);
        printf("Event Message: %s\n", log->log_entries[i].event_message);
        printf("Timestamp: %s\n\n", ctime(&log->log_entries[i].timestamp));
    }
}

int main() {
    Log log;
    initialize_log(&log);

    add_entry(&log, "INFO", "Program started.");
    add_entry(&log, "WARNING", "Memory usage is high.");
    add_entry(&log, "ERROR", "File not found.");

    print_log(&log);

    return 0;
}