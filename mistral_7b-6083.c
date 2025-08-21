//MISTRAL-7B DATASET v1.0 Category: System event logger ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_EVENTS 10
#define MAX_EVENT_LEN 100
#define EVENT_LOG_FILE "event_log.txt"

typedef struct {
    char event[MAX_EVENT_LEN];
    time_t timestamp;
} EventLogEntry;

EventLogEntry event_log[MAX_EVENTS];
int log_index = 0;

void log_event(const char *event_msg) {
    if (log_index >= MAX_EVENTS) {
        printf("Error: Event log is full. Dropping event: %s\n", event_msg);
        return;
    }

    strncpy(event_log[log_index].event, event_msg, MAX_EVENT_LEN - 1);
    event_log[log_index].timestamp = time(NULL);

    log_index++;
}

int main() {
    FILE *log_file;

    printf("Starting event logger...\n");

    log_file = fopen(EVENT_LOG_FILE, "w");
    if (log_file == NULL) {
        perror("Error opening event log file.");
        exit(1);
    }

    // Sample events
    log_event("System initialized");
    log_event("Temperature sensor reading: 25.5°C");
    log_event("LED turned on");
    log_event("Motor started");

    // Write events to file
    for (int i = 0; i < log_index; i++) {
        fprintf(log_file, "%s - %s\n", ctime(&event_log[i].timestamp), event_log[i].event);
    }

    fclose(log_file);

    printf("Event logger completed.\n");

    return 0;
}