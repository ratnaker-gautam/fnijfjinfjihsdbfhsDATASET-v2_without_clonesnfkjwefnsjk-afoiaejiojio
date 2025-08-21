//Falcon-180B DATASET v1.0 Category: System event logger ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_EVENT_SIZE 1024
#define MAX_EVENT_COUNT 1000

typedef struct {
    char event_name[MAX_EVENT_SIZE];
    time_t event_time;
} Event;

int event_count = 0;
Event events[MAX_EVENT_COUNT];

void log_event(const char* event_name) {
    if (event_count >= MAX_EVENT_COUNT) {
        printf("ERROR: Event buffer is full.\n");
        return;
    }

    strncpy(events[event_count].event_name, event_name, MAX_EVENT_SIZE);
    events[event_count].event_time = time(NULL);
    event_count++;
}

void print_event_log() {
    printf("Event Log:\n\n");
    printf("Name\t\tTime\n");
    printf("------------------------------------------------\n");

    for (int i = 0; i < event_count; i++) {
        printf("%s\t\t%s\n", events[i].event_name, ctime(&events[i].event_time));
    }
}

int main() {
    log_event("Program started.");
    sleep(1);
    log_event("First event.");
    sleep(2);
    log_event("Second event.");
    sleep(3);
    log_event("Third event.");

    print_event_log();

    return 0;
}