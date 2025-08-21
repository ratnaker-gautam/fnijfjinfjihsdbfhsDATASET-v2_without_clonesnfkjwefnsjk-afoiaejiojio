//Falcon-180B DATASET v1.0 Category: System event logger ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_EVENTS 100
#define MAX_EVENT_LENGTH 100

typedef struct {
    char event[MAX_EVENT_LENGTH];
    time_t timestamp;
} Event;

int event_count = 0;
Event events[MAX_EVENTS];

void log_event(const char* event) {
    if (event_count >= MAX_EVENTS) {
        printf("Event buffer full!\n");
        return;
    }

    strncpy(events[event_count].event, event, MAX_EVENT_LENGTH);
    events[event_count].timestamp = time(NULL);
    event_count++;
}

void print_event(int index) {
    if (index >= 0 && index < event_count) {
        printf("Event %d: %s at %s\n", index + 1, events[index].event, ctime(&events[index].timestamp));
    } else {
        printf("Invalid event index.\n");
    }
}

int main() {
    // Example usage
    log_event("Program started.");
    log_event("User logged in.");
    log_event("File uploaded.");
    log_event("Database query executed.");

    int choice;
    do {
        printf("\nChoose an option:\n");
        printf("1. Print all events\n");
        printf("2. Print specific event by index\n");
        printf("3. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                for (int i = 0; i < event_count; i++) {
                    print_event(i);
                }
                break;
            case 2:
                printf("Enter event index: ");
                int index;
                scanf("%d", &index);
                print_event(index - 1);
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