//Gemma-7B DATASET v1.0 Category: System event logger ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define LOG_SIZE 1024
#define MAX_EVENT_LEN 256

typedef struct EventLog {
    char **events;
    int size;
    int used;
} EventLog;

EventLog *log_init() {
    EventLog *log = malloc(sizeof(EventLog));
    log->events = malloc(LOG_SIZE * sizeof(char *));
    log->size = LOG_SIZE;
    log->used = 0;
    return log;
}

void log_add(EventLog *log, char *event) {
    if (log->used == log->size) {
        log_grow(log);
    }
    log->events[log->used++] = strdup(event);
}

void log_grow(EventLog *log) {
    log->events = realloc(log->events, log->size * 2 * sizeof(char *));
    log->size *= 2;
}

int main() {
    EventLog *log = log_init();

    log_add(log, "Someone accessed the secret files.");
    log_add(log, "A suspicious user tried to hack into the system.");
    log_add(log, "The system detected a potential security breach.");
    log_add(log, "The network was compromised.");

    for (int i = 0; i < log->used; i++) {
        printf("%s\n", log->events[i]);
    }

    free(log->events);
    free(log);

    return 0;
}