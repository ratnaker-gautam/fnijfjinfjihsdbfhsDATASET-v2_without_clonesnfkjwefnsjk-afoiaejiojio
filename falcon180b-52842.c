//Falcon-180B DATASET v1.0 Category: System event logger ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_EVENTS 1000
#define EVENT_SIZE 64

typedef struct {
    char message[EVENT_SIZE];
    time_t timestamp;
} event_t;

event_t events[MAX_EVENTS];
int num_events = 0;

void log_event(const char* message) {
    if (num_events >= MAX_EVENTS) {
        printf("Event buffer is full. Discarding event.\n");
        return;
    }

    event_t* event = &events[num_events];
    strncpy(event->message, message, EVENT_SIZE - 1);
    event->message[EVENT_SIZE - 1] = '\0';
    event->timestamp = time(NULL);

    num_events++;
}

void print_events() {
    printf("=== Event Log ===\n");
    for (int i = 0; i < num_events; i++) {
        event_t* event = &events[i];
        printf("%s (%ld)\n", event->message, event->timestamp);
    }
}

int main() {
    log_event("Program started.");

    int choice;
    while (1) {
        printf("\nChoose an option:\n");
        printf("1. Log event\n2. Print event log\n3. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            char message[EVENT_SIZE];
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
            printf("Invalid option.\n");
        }
    }

    return 0;
}