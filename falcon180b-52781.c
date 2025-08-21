//Falcon-180B DATASET v1.0 Category: System event logger ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <errno.h>

#define MAX_EVENT_SIZE 1024
#define MAX_EVENTS 1000


typedef struct {
    time_t timestamp;
    char event[MAX_EVENT_SIZE];
} Event;


static int event_count = 0;
static Event events[MAX_EVENTS];

void log_event(const char* event) {
    if (event_count >= MAX_EVENTS) {
        printf("Error: Event log is full.\n");
        return;
    }

    event_count++;

    time_t now = time(NULL);
    struct tm* tm = localtime(&now);

    strftime(events[event_count - 1].event, MAX_EVENT_SIZE, "%Y-%m-%d %H:%M:%S", tm);
    strncat(events[event_count - 1].event, event, MAX_EVENT_SIZE - strlen(events[event_count - 1].event));
}

void print_events() {
    printf("Event log:\n");
    for (int i = 0; i < event_count; i++) {
        printf("%s: %s\n", events[i].timestamp, events[i].event);
    }
}

int main() {
    log_event("Program started.");

    int choice;
    while (1) {
        printf("Enter choice:\n");
        printf("1. Log event\n");
        printf("2. Print events\n");
        printf("3. Exit\n");

        scanf("%d", &choice);

        switch (choice) {
        case 1:
            char event[MAX_EVENT_SIZE];
            printf("Enter event: ");
            scanf("%s", event);
            log_event(event);
            break;

        case 2:
            print_events();
            break;

        case 3:
            exit(0);

        default:
            printf("Invalid choice.\n");
        }
    }

    return 0;
}