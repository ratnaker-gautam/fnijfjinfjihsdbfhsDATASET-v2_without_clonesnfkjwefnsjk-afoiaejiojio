//Falcon-180B DATASET v1.0 Category: System event logger ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_EVENTS 100
#define EVENT_SIZE 100

typedef struct {
    char event[EVENT_SIZE];
    time_t timestamp;
} Event;

Event events[MAX_EVENTS];
int event_count = 0;

void log_event(const char* event) {
    if (event_count >= MAX_EVENTS) {
        printf("Event buffer full!\n");
        return;
    }

    strncpy(events[event_count].event, event, EVENT_SIZE);
    events[event_count].timestamp = time(NULL);
    event_count++;
}

void display_events() {
    printf("Event log:\n");
    printf("--------------------\n");
    for (int i = 0; i < event_count; i++) {
        printf("%s - %ld\n", events[i].event, events[i].timestamp);
    }
}

int main() {
    srand(time(NULL));

    log_event("Program started");

    int choice;
    do {
        printf("Choose an event to log:\n");
        printf("1. System error\n");
        printf("2. User activity\n");
        printf("3. Program milestone\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                log_event("System error");
                break;
            case 2:
                log_event("User activity");
                break;
            case 3:
                log_event("Program milestone");
                break;
            default:
                printf("Invalid choice\n");
        }
    } while (1);

    display_events();

    return 0;
}