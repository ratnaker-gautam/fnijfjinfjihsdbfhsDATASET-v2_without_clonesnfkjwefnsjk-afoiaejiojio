//Falcon-180B DATASET v1.0 Category: System event logger ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_EVENT_SIZE 1024
#define MAX_EVENT_NUM 1000
#define EVENT_FILE_NAME "event.log"

typedef struct {
    char event[MAX_EVENT_SIZE];
    time_t timestamp;
} Event;

FILE *event_file;
Event events[MAX_EVENT_NUM];
int event_num = 0;

void init_event_logger() {
    event_file = fopen(EVENT_FILE_NAME, "a+");
    if (event_file == NULL) {
        fprintf(stderr, "Failed to open event log file: %s\n", EVENT_FILE_NAME);
        exit(1);
    }
}

void log_event(const char *event_str) {
    if (event_num >= MAX_EVENT_NUM) {
        fprintf(stderr, "Event log is full\n");
        return;
    }

    strncpy(events[event_num].event, event_str, MAX_EVENT_SIZE);
    events[event_num].timestamp = time(NULL);
    event_num++;

    rewind(event_file);
    for (int i = 0; i < event_num; i++) {
        fprintf(event_file, "%s %ld\n", events[i].event, events[i].timestamp);
    }
}

void print_event_log() {
    if (event_file == NULL) {
        fprintf(stderr, "Event log file not initialized\n");
        return;
    }

    rewind(event_file);
    printf("Event log:\n");
    while (fgets(events[event_num - 1].event, MAX_EVENT_SIZE, event_file)!= NULL) {
        printf("%s", events[event_num - 1].event);
    }
}

int main() {
    init_event_logger();

    log_event("Program started");
    log_event("Some event occurred");

    print_event_log();

    fclose(event_file);
    return 0;
}