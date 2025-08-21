//Falcon-180B DATASET v1.0 Category: System event logger ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define EVENT_LOG_MAX_SIZE 1000
#define EVENT_LOG_ENTRY_SIZE 64

typedef struct event_log_entry {
    char event_type[EVENT_LOG_ENTRY_SIZE];
    char event_data[EVENT_LOG_ENTRY_SIZE];
    time_t timestamp;
} EventLogEntry;

typedef struct event_log {
    EventLogEntry entries[EVENT_LOG_MAX_SIZE];
    int num_entries;
} EventLog;

void event_log_init(EventLog* log) {
    log->num_entries = 0;
}

int event_log_add_entry(EventLog* log, char* event_type, char* event_data) {
    if (log->num_entries >= EVENT_LOG_MAX_SIZE) {
        return -1;
    }

    strncpy(log->entries[log->num_entries].event_type, event_type, EVENT_LOG_ENTRY_SIZE);
    strncpy(log->entries[log->num_entries].event_data, event_data, EVENT_LOG_ENTRY_SIZE);
    log->entries[log->num_entries].timestamp = time(NULL);

    log->num_entries++;

    return 0;
}

int event_log_print_entries(EventLog* log) {
    for (int i = 0; i < log->num_entries; i++) {
        printf("Event Type: %s\n", log->entries[i].event_type);
        printf("Event Data: %s\n", log->entries[i].event_data);
        printf("Timestamp: %ld\n\n", log->entries[i].timestamp);
    }

    return 0;
}

int main() {
    EventLog log;
    event_log_init(&log);

    int result = event_log_add_entry(&log, "LOGIN", "User john.doe logged in");
    if (result!= 0) {
        printf("Error adding event to log\n");
        return 1;
    }

    result = event_log_add_entry(&log, "LOGOUT", "User john.doe logged out");
    if (result!= 0) {
        printf("Error adding event to log\n");
        return 1;
    }

    result = event_log_add_entry(&log, "ERROR", "Database connection failed");
    if (result!= 0) {
        printf("Error adding event to log\n");
        return 1;
    }

    event_log_print_entries(&log);

    return 0;
}