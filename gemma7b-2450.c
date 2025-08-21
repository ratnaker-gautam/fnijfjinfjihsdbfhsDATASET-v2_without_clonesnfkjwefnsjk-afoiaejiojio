//Gemma-7B DATASET v1.0 Category: System event logger ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define LOG_SIZE 1024

typedef struct EventLog {
    char **events;
    int size;
    int capacity;
} EventLog;

void log_event(EventLog *log, char *event) {
    time_t t = time(NULL);
    struct tm *tm = localtime(&t);
    char timestamp[100];
    strftime(timestamp, 100, "%Y-%m-%d %H:%M:%S", tm);

    if (log->size >= log->capacity) {
        log_resize(log);
    }

    log->events[log->size++] = strdup(event);
    log->events[log->size - 1] = timestamp;
}

void log_resize(EventLog *log) {
    int new_size = log->capacity * 2;
    log->events = realloc(log->events, new_size * sizeof(char *));
    log->capacity = new_size;
}

int main() {
    EventLog *log = malloc(sizeof(EventLog));
    log->events = malloc(LOG_SIZE * sizeof(char *));
    log->size = 0;
    log->capacity = LOG_SIZE;

    log_event(log, "User logged in");
    log_event(log, "User purchased a product");
    log_event(log, "User clicked on a link");

    for (int i = 0; i < log->size; i++) {
        printf("%s - %s\n", log->events[i], log->events[i + 1]);
    }

    free(log->events);
    free(log);

    return 0;
}