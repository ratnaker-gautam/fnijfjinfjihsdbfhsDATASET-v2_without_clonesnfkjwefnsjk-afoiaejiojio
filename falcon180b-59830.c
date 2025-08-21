//Falcon-180B DATASET v1.0 Category: System event logger ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_EVENT_SIZE 1024
#define MAX_EVENTS 1000

typedef struct {
    char message[MAX_EVENT_SIZE];
    time_t timestamp;
} Event;

int event_count = 0;
Event events[MAX_EVENTS];

void log_event(const char* message) {
    time_t now = time(NULL);
    struct tm* time_info = localtime(&now);
    char timestamp_str[32];
    strftime(timestamp_str, sizeof(timestamp_str), "%Y-%m-%d %H:%M:%S", time_info);

    if (event_count >= MAX_EVENTS) {
        printf("Event log full, oldest event dropped.\n");
        event_count %= MAX_EVENTS;
    }

    strncpy(events[event_count].message, message, MAX_EVENT_SIZE);
    events[event_count].timestamp = now;

    printf("Event logged: %s\n", events[event_count].message);

    event_count++;
}

void print_events() {
    printf("=== Event Log ===\n");
    for (int i = 0; i < event_count; i++) {
        printf("%s - %s\n", ctime(&events[i].timestamp), events[i].message);
    }
}

int main() {
    log_event("Program started");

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
            char message[MAX_EVENT_SIZE];
            fgets(message, sizeof(message), stdin);
            log_event(message);
            break;

        case 2:
            print_events();
            break;

        case 3:
            printf("Exiting...\n");
            break;

        default:
            printf("Invalid choice, try again.\n");
        }
    } while (choice!= 3);

    return 0;
}