//Gemma-7B DATASET v1.0 Category: System event logger ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_LOG_SIZE 1024

typedef struct EventLog {
    char *events;
    int size;
    int capacity;
} EventLog;

EventLog *log_init(int capacity) {
    EventLog *log = malloc(sizeof(EventLog));
    log->events = malloc(capacity * MAX_LOG_SIZE);
    log->size = 0;
    log->capacity = capacity;
    return log;
}

void log_add(EventLog *log, char *event) {
    time_t timestamp = time(NULL);
    struct tm *tm_stamp = localtime(&timestamp);
    char timestamp_str[100];
    strftime(timestamp_str, sizeof(timestamp_str), "%Y-%m-%d %H:%M:%S", tm_stamp);

    int event_length = strlen(event) + 1;
    int log_space = log->size + event_length;

    if (log_space >= log->capacity) {
        log_flush(log);
    }

    log->events[log->size++] = malloc(event_length);
    sprintf(log->events[log->size - 1], "%s - %s", timestamp_str, event);
}

void log_flush(EventLog *log) {
    free(log->events);
    log->events = NULL;
    log->size = 0;
}

int main() {
    EventLog *log = log_init(10);

    log_add(log, "Alice went to the park.");
    log_add(log, "Bob bought a car.");
    log_add(log, "Charlie danced to the music.");

    log_flush(log);

    log_add(log, "Diana went to the movies.");
    log_add(log, "Eve wrote a book.");

    log_flush(log);

    return 0;
}