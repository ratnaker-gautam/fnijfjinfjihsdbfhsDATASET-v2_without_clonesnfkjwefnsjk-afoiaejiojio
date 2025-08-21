//Falcon-180B DATASET v1.0 Category: Intrusion detection system ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_EVENTS 100
#define MAX_LOG_SIZE 100

struct event {
    time_t timestamp;
    char *description;
};

struct event_log {
    struct event events[MAX_EVENTS];
    int num_events;
};

void log_event(struct event_log *log, const char *description) {
    if (log->num_events >= MAX_EVENTS) {
        printf("Event log is full, cannot log event: %s\n", description);
        return;
    }

    struct event *event = &log->events[log->num_events];
    event->timestamp = time(NULL);
    event->description = strdup(description);

    log->num_events++;
}

void print_event_log(struct event_log *log) {
    if (log->num_events == 0) {
        printf("No events to display.\n");
        return;
    }

    printf("Event log:\n");
    for (int i = 0; i < log->num_events; i++) {
        struct event *event = &log->events[i];
        printf("%s (%ld seconds ago)\n", event->description, difftime(time(NULL), event->timestamp));
    }
}

int main() {
    struct event_log log;
    log.num_events = 0;

    log_event(&log, "Program started");

    int choice;
    do {
        printf("Choose an option:\n");
        printf("1. Log an event\n");
        printf("2. Print event log\n");
        printf("3. Exit\n");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                char description[100];
                printf("Enter event description:\n");
                scanf("%s", description);
                log_event(&log, description);
                break;
            case 2:
                print_event_log(&log);
                break;
            case 3:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice. Try again.\n");
        }
    } while (choice!= 3);

    return 0;
}