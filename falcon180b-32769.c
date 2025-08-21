//Falcon-180B DATASET v1.0 Category: System event logger ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_EVENT_SIZE 1024
#define MAX_EVENTS 1000

typedef struct event {
    char message[MAX_EVENT_SIZE];
    time_t timestamp;
} Event;

Event events[MAX_EVENTS];
int event_count = 0;

void log_event(const char* message) {
    if (event_count >= MAX_EVENTS) {
        return;
    }

    strncpy(events[event_count].message, message, MAX_EVENT_SIZE - 1);
    events[event_count].message[MAX_EVENT_SIZE - 1] = '\0';

    time_t now = time(NULL);
    events[event_count].timestamp = now;

    event_count++;
}

void print_events() {
    printf("Timestamp\tMessage\n");
    for (int i = 0; i < event_count; i++) {
        printf("%ld\t%s\n", events[i].timestamp, events[i].message);
    }
}

int main() {
    log_event("Program started");

    int choice;
    do {
        printf("Enter your choice:\n");
        printf("1. Log event\n");
        printf("2. Print events\n");
        printf("3. Exit\n");

        scanf("%d", &choice);

        switch (choice) {
        case 1:
            char message[MAX_EVENT_SIZE];
            printf("Enter event message: ");
            scanf("%s", message);
            log_event(message);
            break;
        case 2:
            print_events();
            break;
        case 3:
            exit(0);
        default:
            printf("Invalid choice\n");
        }
    } while (1);

    return 0;
}