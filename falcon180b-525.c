//Falcon-180B DATASET v1.0 Category: System event logger ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_EVENT_SIZE 1024 // Maximum size of an event
#define MAX_EVENTS 1000 // Maximum number of events to store

typedef struct {
    char message[MAX_EVENT_SIZE]; // Event message
    time_t timestamp; // Event timestamp
} Event;

static Event events[MAX_EVENTS]; // Event buffer
static int event_count = 0; // Number of events

// Function to log an event
void log_event(const char* message) {
    if (event_count >= MAX_EVENTS) {
        return; // Event buffer is full
    }

    strncpy(events[event_count].message, message, MAX_EVENT_SIZE - 1);
    events[event_count].message[MAX_EVENT_SIZE - 1] = '\0'; // Null-terminate message
    events[event_count].timestamp = time(NULL);
    event_count++;
}

// Function to print all events
void print_events() {
    if (event_count == 0) {
        printf("No events to print.\n");
        return;
    }

    printf("Event log:\n");
    for (int i = 0; i < event_count; i++) {
        printf("[%ld] %s\n", events[i].timestamp, events[i].message);
    }
}

int main() {
    log_event("Program started.");

    int choice;
    do {
        printf("\n1. Log an event\n2. Print event log\n3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            printf("Enter event message: ");
            char message[MAX_EVENT_SIZE];
            fgets(message, MAX_EVENT_SIZE, stdin);
            log_event(message);
            break;

        case 2:
            print_events();
            break;

        case 3:
            printf("Exiting program...\n");
            break;

        default:
            printf("Invalid choice.\n");
        }
    } while (choice!= 3);

    return 0;
}