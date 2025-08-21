//Gemma-7B DATASET v1.0 Category: System event logger ; Style: invasive
#include <stdio.h>
#include <string.h>

#define MAX_EVENTS 1024

typedef struct EventLog {
    char **events;
    int head;
    int tail;
} EventLog;

EventLog *log_init() {
    EventLog *log = malloc(sizeof(EventLog));
    log->events = malloc(MAX_EVENTS * sizeof(char *));
    log->head = 0;
    log->tail = 0;
    return log;
}

void log_add(EventLog *log, char *event) {
    log->events[log->tail] = strdup(event);
    log->tail++;

    if (log->tail == log->head) {
        log->head++;
    }

    if (log->head == log->tail) {
        log_flush(log);
    }
}

void log_flush(EventLog *log) {
    FILE *fp = fopen("event.log", "a");
    for (int i = log->head; i < log->tail; i++) {
        fprintf(fp, "%s\n", log->events[i]);
    }
    fclose(fp);
}

int main() {
    EventLog *log = log_init();

    log_add(log, "User logged in");
    log_add(log, "User purchased item");
    log_add(log, "User clicked on advertisement");

    log_flush(log);

    return 0;
}