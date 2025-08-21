//Falcon-180B DATASET v1.0 Category: System event logger ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_EVENT_SIZE 256
#define MAX_EVENTS 100

typedef struct {
    char event[MAX_EVENT_SIZE];
    time_t timestamp;
} Event;

void log_event(const char* event) {
    static Event events[MAX_EVENTS];
    static int num_events = 0;
    time_t now = time(NULL);
    if (num_events >= MAX_EVENTS) {
        printf("Event buffer full, dropping oldest event.\n");
        num_events = 0;
    }
    strncpy(events[num_events].event, event, MAX_EVENT_SIZE);
    events[num_events].timestamp = now;
    num_events++;
    printf("Logged event: %s\n", event);
}

void display_events() {
    static Event events[MAX_EVENTS];
    static int num_events = 0;
    if (num_events == 0) {
        printf("No events to display.\n");
        return;
    }
    printf("Event log:\n");
    for (int i = num_events - 1; i >= 0; i--) {
        printf("%s - %s\n", events[i].event, ctime(&events[i].timestamp));
    }
}

int main() {
    srand(time(NULL));
    int choice;
    while (1) {
        printf("1. Log event\n2. Display event log\n3. Exit\n");
        scanf("%d", &choice);
        switch (choice) {
        case 1:
            char event[MAX_EVENT_SIZE];
            sprintf(event, "Event %d: %s", rand() % 1000, "Something happened");
            log_event(event);
            break;
        case 2:
            display_events();
            break;
        case 3:
            exit(0);
        default:
            printf("Invalid choice.\n");
        }
    }
    return 0;
}