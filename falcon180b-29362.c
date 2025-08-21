//Falcon-180B DATASET v1.0 Category: System event logger ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_EVENT_SIZE 1000
#define MAX_EVENTS 100

typedef struct {
    char event_type[20];
    char event_data[MAX_EVENT_SIZE];
    time_t event_time;
} Event;

int event_count = 0;
Event events[MAX_EVENTS];

void log_event(char* event_type, char* event_data) {
    if (event_count >= MAX_EVENTS) {
        printf("Event buffer is full.\n");
        return;
    }

    strncpy(events[event_count].event_type, event_type, 20);
    strncpy(events[event_count].event_data, event_data, MAX_EVENT_SIZE);
    events[event_count].event_time = time(NULL);

    event_count++;
}

void print_events() {
    printf("Event log:\n");
    for (int i = 0; i < event_count; i++) {
        printf("%s - %s - %s\n", events[i].event_type, events[i].event_data, ctime(&events[i].event_time));
    }
}

int main() {
    log_event("Program started", "");
    sleep(2);
    log_event("User logged in", "John Doe");
    sleep(2);
    log_event("File opened", "data.txt");
    sleep(2);
    log_event("Data written", "Hello, world!");
    sleep(2);
    log_event("File closed", "");
    print_events();
    return 0;
}