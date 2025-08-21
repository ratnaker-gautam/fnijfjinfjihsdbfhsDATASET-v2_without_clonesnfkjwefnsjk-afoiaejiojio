//Falcon-180B DATASET v1.0 Category: Intrusion detection system ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_LINE_LEN 1024
#define MAX_EVENT_LEN 256
#define MAX_EVENT_COUNT 1000

typedef struct {
    char *event;
    time_t time;
} Event;

typedef struct {
    int count;
    Event events[MAX_EVENT_COUNT];
} EventLog;

void init_event_log(EventLog *log) {
    memset(log, 0, sizeof(EventLog));
}

void log_event(EventLog *log, char *event) {
    time_t now = time(NULL);
    struct tm *tm = localtime(&now);
    char time_str[32];
    strftime(time_str, sizeof(time_str), "%Y-%m-%d %H:%M:%S", tm);
    printf("%s - %s\n", time_str, event);

    if (log->count >= MAX_EVENT_COUNT) {
        printf("Event log is full. Discarding new event.\n");
        return;
    }

    log->events[log->count].event = strdup(event);
    log->events[log->count].time = now;
    log->count++;
}

void print_event_log(EventLog *log) {
    if (log->count == 0) {
        printf("No events logged.\n");
        return;
    }

    printf("Event log:\n");
    for (int i = 0; i < log->count; i++) {
        printf("%s - %s\n", ctime(&log->events[i].time), log->events[i].event);
    }
}

void free_event_log(EventLog *log) {
    for (int i = 0; i < log->count; i++) {
        free(log->events[i].event);
    }
    memset(log, 0, sizeof(EventLog));
}

int main() {
    char input[MAX_LINE_LEN];
    EventLog event_log;

    init_event_log(&event_log);

    while (fgets(input, MAX_LINE_LEN, stdin)!= NULL) {
        char *event = strtok(input, " ");
        if (event == NULL) {
            continue;
        }

        if (strcasecmp(event, "login") == 0 ||
            strcasecmp(event, "logout") == 0 ||
            strcasecmp(event, "file_access") == 0) {
            log_event(&event_log, input);
        }
    }

    print_event_log(&event_log);
    free_event_log(&event_log);

    return 0;
}