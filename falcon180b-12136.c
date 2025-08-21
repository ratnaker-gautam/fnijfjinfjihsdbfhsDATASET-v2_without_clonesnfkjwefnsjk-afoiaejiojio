//Falcon-180B DATASET v1.0 Category: System event logger ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define LOG_FILENAME "system_event_log.txt"
#define MAX_LOG_ENTRIES 1000
#define MAX_ENTRY_LENGTH 256

typedef struct {
    char event_type[MAX_ENTRY_LENGTH];
    char event_description[MAX_ENTRY_LENGTH];
    time_t event_timestamp;
} LogEntry;

FILE* log_file = NULL;
int log_entries_count = 0;

void open_log_file() {
    log_file = fopen(LOG_FILENAME, "a+");
    if (log_file == NULL) {
        printf("Failed to open log file: %s\n", LOG_FILENAME);
        exit(1);
    }
}

void close_log_file() {
    if (log_file!= NULL) {
        fclose(log_file);
        log_file = NULL;
    }
}

void log_event(const char* event_type, const char* event_description) {
    if (log_entries_count >= MAX_LOG_ENTRIES) {
        printf("Log is full. Cannot log event.\n");
        return;
    }

    LogEntry entry;
    strncpy(entry.event_type, event_type, MAX_ENTRY_LENGTH);
    strncpy(entry.event_description, event_description, MAX_ENTRY_LENGTH);
    entry.event_timestamp = time(NULL);

    fprintf(log_file, "%s %s\n", entry.event_type, entry.event_description);
    log_entries_count++;
}

void print_log_entries() {
    if (log_file == NULL) {
        printf("Log file is not open.\n");
        return;
    }

    rewind(log_file);
    printf("Log entries:\n");
    while (!feof(log_file)) {
        LogEntry entry;
        if (fscanf(log_file, "%s %s %ld\n", entry.event_type, entry.event_description, &entry.event_timestamp) == 3) {
            printf("%s %s %s\n", entry.event_type, entry.event_description, ctime(&entry.event_timestamp));
        }
    }
}

int main() {
    open_log_file();

    log_event("System started", "The system has been started.");
    log_event("User login", "John Doe has logged in.");
    log_event("File created", "The file 'example.txt' has been created.");

    print_log_entries();

    close_log_file();

    return 0;
}