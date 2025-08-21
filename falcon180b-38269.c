//Falcon-180B DATASET v1.0 Category: System event logger ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_EVENTS 1000
#define EVENT_SIZE 256

typedef struct {
    char message[EVENT_SIZE];
    time_t timestamp;
} Event;

Event events[MAX_EVENTS];
int num_events = 0;

void log_event(const char* message) {
    time_t now = time(NULL);
    strncpy(events[num_events].message, message, EVENT_SIZE - 1);
    events[num_events].timestamp = now;
    num_events++;
}

void print_events() {
    printf("Event log:\n");
    for (int i = 0; i < num_events; i++) {
        printf("%s (%ld)\n", events[i].message, events[i].timestamp);
    }
}

int main() {
    log_event("Program started");
    log_event("Initialized data structures");
    log_event("Entered main event loop");

    int choice;
    do {
        printf("\nChoose an option:\n"
               "1. Log an event\n"
               "2. Print event log\n"
               "3. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            printf("Enter event message: ");
            char message[EVENT_SIZE];
            fgets(message, EVENT_SIZE, stdin);
            log_event(message);
            break;
        case 2:
            print_events();
            break;
        case 3:
            printf("Exiting...\n");
            break;
        default:
            printf("Invalid choice\n");
        }
    } while (choice!= 3);

    return 0;
}