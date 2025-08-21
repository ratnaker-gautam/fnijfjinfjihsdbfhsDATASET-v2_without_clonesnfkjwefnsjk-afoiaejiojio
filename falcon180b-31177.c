//Falcon-180B DATASET v1.0 Category: System event logger ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_EVENTS 100
#define EVENT_BUFFER_SIZE 1024

typedef struct {
    char event_type[32];
    char event_message[EVENT_BUFFER_SIZE];
    time_t event_timestamp;
} Event;

Event events[MAX_EVENTS];
int event_count = 0;

void log_event(char* event_type, char* event_message) {
    if (event_count >= MAX_EVENTS) {
        printf("Event buffer full. Cannot log event.\n");
        return;
    }

    strncpy(events[event_count].event_type, event_type, 32);
    strncpy(events[event_count].event_message, event_message, EVENT_BUFFER_SIZE);
    events[event_count].event_timestamp = time(NULL);

    event_count++;
}

void print_events() {
    printf("Event log:\n");
    for (int i = 0; i < event_count; i++) {
        printf("%s: %s\n", events[i].event_type, events[i].event_message);
    }
}

int main() {
    log_event("Program start", "Enthusiastic event logger started");

    int choice;
    char input[32];

    while (1) {
        printf("Enter choice (log/print/exit): ");
        scanf("%s", input);

        if (strcmp(input, "log") == 0) {
            printf("Enter event type: ");
            scanf("%s", input);
            printf("Enter event message: ");
            scanf("%s", events[event_count-1].event_message);
        } else if (strcmp(input, "print") == 0) {
            print_events();
        } else if (strcmp(input, "exit") == 0) {
            break;
        } else {
            printf("Invalid choice. Try again.\n");
        }
    }

    return 0;
}