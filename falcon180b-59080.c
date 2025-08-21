//Falcon-180B DATASET v1.0 Category: System event logger ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/time.h>

#define MAX_EVENT_SIZE 256
#define MAX_LOG_SIZE 1000

typedef struct {
    char event[MAX_EVENT_SIZE];
    struct timeval timestamp;
} Event;

typedef struct {
    Event events[MAX_LOG_SIZE];
    int num_events;
} Log;

void log_event(Log *log, const char *event) {
    struct timeval now;
    gettimeofday(&now, NULL);

    if (log->num_events >= MAX_LOG_SIZE) {
        fprintf(stderr, "Log is full, dropping event: %s\n", event);
        return;
    }

    strncpy(log->events[log->num_events].event, event, MAX_EVENT_SIZE);
    log->events[log->num_events].timestamp = now;
    log->num_events++;
}

void print_log(const Log *log) {
    for (int i = 0; i < log->num_events; i++) {
        printf("%s %ld.%06ld\n", log->events[i].event,
               log->events[i].timestamp.tv_sec, log->events[i].timestamp.tv_usec);
    }
}

int main() {
    Log log;
    log.num_events = 0;

    log_event(&log, "Program started");

    for (int i = 0; i < 10; i++) {
        char event[MAX_EVENT_SIZE];
        sprintf(event, "Event %d", i);
        log_event(&log, event);
        sleep(1);
    }

    log_event(&log, "Program ended");

    print_log(&log);

    return 0;
}