//Falcon-180B DATASET v1.0 Category: System event logger ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_EVENT_LENGTH 1024
#define MAX_EVENT_COUNT 100

typedef struct {
    char event[MAX_EVENT_LENGTH];
    time_t timestamp;
    int count;
} Event;

Event events[MAX_EVENT_COUNT];
int eventCount = 0;

void logEvent(const char* event) {
    time_t now = time(NULL);

    for (int i = 0; i < eventCount; i++) {
        if (strcmp(events[i].event, event) == 0) {
            events[i].count++;
            events[i].timestamp = now;
            return;
        }
    }

    if (eventCount >= MAX_EVENT_COUNT) {
        printf("Error: Maximum event count reached.\n");
        return;
    }

    strncpy(events[eventCount].event, event, MAX_EVENT_LENGTH);
    events[eventCount].timestamp = now;
    events[eventCount].count = 1;
    eventCount++;
}

void printEventLog() {
    printf("Event log:\n");
    for (int i = 0; i < eventCount; i++) {
        printf("%s: %d occurrences at %s\n", events[i].event, events[i].count, ctime(&events[i].timestamp));
    }
}

int main() {
    logEvent("Program started");

    int choice;
    do {
        printf("\nChoose an option:\n");
        printf("1. Log an event\n");
        printf("2. Print event log\n");
        printf("3. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            char event[MAX_EVENT_LENGTH];
            printf("Enter event: ");
            scanf("%s", event);
            logEvent(event);
            break;
        case 2:
            printEventLog();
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