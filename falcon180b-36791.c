//Falcon-180B DATASET v1.0 Category: System event logger ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_EVENT_LEN 1024
#define MAX_EVENTS 1000
#define EVENT_FILE "events.log"

typedef struct {
    char message[MAX_EVENT_LEN];
    time_t timestamp;
} Event;

Event events[MAX_EVENTS];
int event_count = 0;

void log_event(const char* message) {
    if (event_count >= MAX_EVENTS) {
        printf("Error: Event buffer is full.\n");
        return;
    }

    time_t now = time(NULL);
    strftime(events[event_count].message, MAX_EVENT_LEN, "%Y-%m-%d %H:%M:%S", localtime(&now));
    strncat(events[event_count].message, message, MAX_EVENT_LEN - strlen(events[event_count].message));
    events[event_count].timestamp = now;

    event_count++;
}

void print_events() {
    if (event_count == 0) {
        printf("No events to display.\n");
        return;
    }

    printf("Event Timestamp\n");
    for (int i = 0; i < event_count; i++) {
        printf("%s %s\n", events[i].message, ctime(&events[i].timestamp));
    }
}

int main() {
    log_event("Program started.");

    int choice;
    while (1) {
        printf("\n1. Log event\n2. Print events\n3. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            printf("Enter event message: ");
            char message[MAX_EVENT_LEN];
            fgets(message, MAX_EVENT_LEN, stdin);
            log_event(message);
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