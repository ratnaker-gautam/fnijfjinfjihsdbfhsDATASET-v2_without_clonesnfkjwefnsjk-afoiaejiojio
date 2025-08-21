//MISTRAL-7B DATASET v1.0 Category: System event logger ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_EVENTS 100
#define EVENT_SIZE 256
#define LOG_FILE "event_log.txt"

typedef struct {
    char timestamp[20];
    char event[EVENT_SIZE];
} EventLog;

void create_timestamp(char timestamp[]) {
    time_t now = time(NULL);
    strftime(timestamp, sizeof(timestamp), "%Y-%m-%d %H:%M:%S", localtime(&now));
}

void log_event(const char* event) {
    FILE* log_file = fopen(LOG_FILE, "a");
    EventLog new_log;

    if (log_file == NULL) {
        printf("Error: Unable to open log file.\n");
        return;
    }

    create_timestamp(new_log.timestamp);
    strncpy(new_log.event, event, EVENT_SIZE);

    fprintf(log_file, "%s - %s\n", new_log.timestamp, new_log.event);
    fclose(log_file);

    printf("Event logged: %s\n", event);
}

int main() {
    char event[EVENT_SIZE];
    int i;

    for (i = 0; i < MAX_EVENTS; i++) {
        printf("Enter event %d: ", i + 1);
        fgets(event, EVENT_SIZE, stdin);
        event[strcspn(event, "\n")] = '\0'; // Remove newline character
        log_event(event);
    }

    printf("Event logging completed.\n");
    return 0;
}