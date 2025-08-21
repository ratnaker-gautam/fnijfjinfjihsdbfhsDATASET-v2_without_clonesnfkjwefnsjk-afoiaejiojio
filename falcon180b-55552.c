//Falcon-180B DATASET v1.0 Category: System event logger ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_LOG_SIZE 1000
#define LOG_FILE "event.log"

typedef struct {
    char event[100];
    time_t timestamp;
} Event;

FILE *log_file;
Event events[MAX_LOG_SIZE];
int event_count = 0;

void init_log() {
    log_file = fopen(LOG_FILE, "a");
    if (log_file == NULL) {
        printf("Error: Unable to open log file.\n");
        exit(1);
    }
}

void log_event(const char *event_str) {
    Event event;
    strcpy(event.event, event_str);
    time(&event.timestamp);

    if (event_count >= MAX_LOG_SIZE) {
        printf("Error: Log is full.\n");
        return;
    }

    events[event_count++] = event;
    fprintf(log_file, "%s - %ld\n", event.event, event.timestamp);
}

void print_log() {
    if (event_count == 0) {
        printf("Log is empty.\n");
        return;
    }

    printf("Log:\n");
    for (int i = 0; i < event_count; i++) {
        printf("%s - %s\n", events[i].event, ctime(&events[i].timestamp));
    }
}

int main() {
    init_log();

    log_event("Program started");
    sleep(1);
    log_event("First event");
    sleep(2);
    log_event("Second event");
    sleep(3);
    log_event("Third event");

    print_log();

    fclose(log_file);
    return 0;
}