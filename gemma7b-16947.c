//Gemma-7B DATASET v1.0 Category: System event logger ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LOG_SIZE 1024

typedef struct EventLog {
    char **events;
    int size;
    int capacity;
} EventLog;

EventLog *log_init(int capacity) {
    EventLog *log = malloc(sizeof(EventLog));
    log->events = malloc(sizeof(char *) * capacity);
    log->size = 0;
    log->capacity = capacity;

    return log;
}

void log_add(EventLog *log, char *event) {
    if (log->size == log->capacity) {
        log_expand(log);
    }

    log->events[log->size++] = event;
}

void log_print(EventLog *log) {
    for (int i = 0; i < log->size; i++) {
        printf("%s\n", log->events[i]);
    }
}

void log_expand(EventLog *log) {
    log->events = realloc(log->events, sizeof(char *) * log->capacity * 2);
    log->capacity *= 2;
}

int main() {
    EventLog *log = log_init(MAX_LOG_SIZE);

    log_add(log, "Cat sat on the mat.");
    log_add(log, "The sun shone bright.");
    log_add(log, "A symphony played.");

    log_print(log);

    return 0;
}