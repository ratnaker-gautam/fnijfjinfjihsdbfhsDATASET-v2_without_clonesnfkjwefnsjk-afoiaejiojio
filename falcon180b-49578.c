//Falcon-180B DATASET v1.0 Category: System event logger ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdarg.h>
#include <string.h>

#define MAX_EVENT_LENGTH 1024
#define MAX_EVENT_NUM 1000

typedef struct {
    char event[MAX_EVENT_LENGTH];
    time_t timestamp;
} Event;

typedef struct {
    Event events[MAX_EVENT_NUM];
    int current_event;
} EventLog;

void event_log_init(EventLog *log) {
    log->current_event = 0;
    memset(log->events, 0, sizeof(log->events));
}

void event_log_add(EventLog *log, const char *format,...) {
    if (log->current_event >= MAX_EVENT_NUM) {
        printf("Event log is full, discarding event.\n");
        return;
    }

    va_list args;
    va_start(args, format);
    vsnprintf(log->events[log->current_event].event, MAX_EVENT_LENGTH, format, args);
    log->events[log->current_event].timestamp = time(NULL);
    va_end(args);

    log->current_event++;
}

void event_log_print(const EventLog *log) {
    for (int i = 0; i < log->current_event; i++) {
        printf("[%ld] %s\n", log->events[i].timestamp, log->events[i].event);
    }
}

int main() {
    srand(time(NULL));
    EventLog log;
    event_log_init(&log);

    for (int i = 0; i < 50; i++) {
        char event_type[10] = {0};
        sprintf(event_type, "Event %d", rand() % 10);
        event_log_add(&log, "A %s occurred at %ld seconds.", event_type, time(NULL));
    }

    event_log_print(&log);

    return 0;
}