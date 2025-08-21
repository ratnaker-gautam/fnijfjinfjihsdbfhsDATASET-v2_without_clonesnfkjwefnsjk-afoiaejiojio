//Falcon-180B DATASET v1.0 Category: System event logger ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_EVENT_LOG_SIZE 1000
#define EVENT_LOG_FILE "event_log.txt"

typedef struct {
    char event_type[20];
    char event_description[80];
    time_t timestamp;
} EventLogEntry;

FILE *event_log_file;
int event_log_size = 0;

void initialize_event_log() {
    event_log_file = fopen(EVENT_LOG_FILE, "w");
    if (event_log_file == NULL) {
        printf("Error initializing event log file.\n");
        exit(1);
    }
}

void write_event_log_entry(const char *event_type, const char *event_description) {
    if (event_log_size >= MAX_EVENT_LOG_SIZE) {
        printf("Event log is full. Cannot write event.\n");
        return;
    }

    EventLogEntry entry;
    strncpy(entry.event_type, event_type, 20);
    strncpy(entry.event_description, event_description, 80);
    time(&entry.timestamp);

    fprintf(event_log_file, "%s - %s - %ld\n", entry.event_type, entry.event_description, entry.timestamp);

    event_log_size++;
}

void close_event_log() {
    fclose(event_log_file);
}

int main() {
    initialize_event_log();

    write_event_log_entry("System start", "Program started successfully.");

    int i;
    for (i = 0; i < 10; i++) {
        write_event_log_entry("User action", "User clicked button.");
    }

    close_event_log();

    return 0;
}