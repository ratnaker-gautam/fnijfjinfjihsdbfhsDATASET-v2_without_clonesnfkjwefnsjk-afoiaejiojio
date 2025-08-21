//Falcon-180B DATASET v1.0 Category: System event logger ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_EVENT_SIZE 100
#define MAX_EVENTS 100

typedef struct {
    char event[MAX_EVENT_SIZE];
    time_t timestamp;
} Event;

int event_count = 0;
Event events[MAX_EVENTS];

void log_event(const char* event) {
    struct tm tm;
    time_t now = time(NULL);
    localtime_r(&now, &tm);
    char timestamp[30];
    strftime(timestamp, sizeof(timestamp), "%Y-%m-%d %H:%M:%S", &tm);
    printf("Event logged: %s (%s)\n", event, timestamp);
    if (event_count < MAX_EVENTS) {
        strncpy(events[event_count].event, event, MAX_EVENT_SIZE);
        events[event_count].timestamp = now;
        event_count++;
    } else {
        printf("Event buffer full. Dropping event.\n");
    }
}

void print_event_log() {
    printf("Event log:\n");
    for (int i = 0; i < event_count; i++) {
        printf("%s (%s)\n", events[i].event, ctime(&events[i].timestamp));
    }
}

int main() {
    log_event("Program started");
    int choice;
    do {
        printf("Choose an option:\n");
        printf("1. Log an event\n");
        printf("2. Print event log\n");
        printf("3. Exit\n");
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                char event[MAX_EVENT_SIZE];
                printf("Enter event to log:\n");
                scanf("%s", event);
                log_event(event);
                break;
            case 2:
                print_event_log();
                break;
            case 3:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice.\n");
        }
    } while (choice!= 3);

    return 0;
}