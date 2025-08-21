//Falcon-180B DATASET v1.0 Category: System event logger ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_EVENT_SIZE 1024
#define MAX_EVENTS 1000

// Event structure
typedef struct {
    char message[MAX_EVENT_SIZE];
    time_t timestamp;
} Event;

// Event logger
typedef struct {
    int num_events;
    Event events[MAX_EVENTS];
} EventLogger;

// Initialize the event logger
void init_event_logger(EventLogger *logger) {
    logger->num_events = 0;
}

// Add an event to the logger
void add_event(EventLogger *logger, const char *message) {
    time_t now = time(NULL);
    strncpy(logger->events[logger->num_events].message, message, MAX_EVENT_SIZE);
    logger->events[logger->num_events].timestamp = now;
    logger->num_events++;
}

// Print the event log
void print_event_log(const EventLogger *logger) {
    for (int i = 0; i < logger->num_events; i++) {
        printf("%s - %s\n", ctime(&logger->events[i].timestamp), logger->events[i].message);
    }
}

// Example usage
int main() {
    EventLogger logger;
    init_event_logger(&logger);

    add_event(&logger, "Program started");

    int choice;
    do {
        printf("Enter your choice:\n");
        printf("1. Add event\n");
        printf("2. Print event log\n");
        printf("3. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                char message[MAX_EVENT_SIZE];
                printf("Enter message: ");
                scanf("%s", message);
                add_event(&logger, message);
                break;
            case 2:
                print_event_log(&logger);
                break;
            case 3:
                exit(0);
            default:
                printf("Invalid choice\n");
        }
    } while (choice!= 3);

    return 0;
}