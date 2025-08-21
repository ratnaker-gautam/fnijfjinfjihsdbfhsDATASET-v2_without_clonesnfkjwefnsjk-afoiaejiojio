//Gemma-7B DATASET v1.0 Category: System event logger ; Style: single-threaded
#include <stdio.h>
#include <time.h>
#include <string.h>

#define MAX_EVENT_SIZE 256

typedef struct EventLog {
    char *events;
    int size;
    int head;
    int tail;
} EventLog;

void logEvent(EventLog *log, char *event) {
    time_t t = time(NULL);
    struct tm *tm = localtime(&t);
    char timestamp[20];
    strftime(timestamp, 20, "%Y-%m-%d %H:%M:%S", tm);

    if (log->size == log->head) {
        log->events = realloc(log->events, log->size * 2);
        log->size *= 2;
    }

    sprintf(log->events + log->tail * MAX_EVENT_SIZE, "%s: %s", timestamp, event);
    log->tail++;

    if (log->tail == log->size) {
        log->tail = 0;
    }
}

int main() {
    EventLog log;
    log.events = malloc(MAX_EVENT_SIZE);
    log.size = 1;
    log.head = 0;
    log.tail = 0;

    logEvent(&log, "System started");
    logEvent(&log, "User logged in");
    logEvent(&log, "File downloaded");
    logEvent(&log, "System crashed");

    for (int i = 0; i < log.tail; i++) {
        printf("%s: %s\n", log.events[i * MAX_EVENT_SIZE], log.events[i * MAX_EVENT_SIZE + 1]);
    }

    return 0;
}