//Falcon-180B DATASET v1.0 Category: System event logger ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_EVENT_SIZE 1024
#define MAX_EVENTS 1000

// Event structure
typedef struct {
    char message[MAX_EVENT_SIZE];
    time_t timestamp;
} Event;

// Event log structure
typedef struct {
    int eventCount;
    Event events[MAX_EVENTS];
} EventLog;

// Function prototypes
void initEventLog(EventLog* log);
int addEvent(EventLog* log, const char* message);
void printEventLog(const EventLog* log);

// Main function
int main() {
    EventLog log;
    initEventLog(&log);

    int choice;
    while (1) {
        printf("Event Logger Menu:\n");
        printf("1. Add event\n2. Print event log\n3. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            printf("Enter event message: ");
            char message[MAX_EVENT_SIZE];
            scanf("%[^\n]", message);
            addEvent(&log, message);
            break;

        case 2:
            printEventLog(&log);
            break;

        case 3:
            exit(0);

        default:
            printf("Invalid choice.\n");
        }
    }

    return 0;
}

// Initialize event log
void initEventLog(EventLog* log) {
    log->eventCount = 0;
    memset(log->events, 0, sizeof(log->events));
}

// Add event to log
int addEvent(EventLog* log, const char* message) {
    if (log->eventCount >= MAX_EVENTS) {
        printf("Event log is full.\n");
        return -1;
    }

    strncpy(log->events[log->eventCount].message, message, MAX_EVENT_SIZE - 1);
    log->events[log->eventCount].message[MAX_EVENT_SIZE - 1] = '\0';

    time_t now = time(NULL);
    log->events[log->eventCount].timestamp = now;

    log->eventCount++;

    return 0;
}

// Print event log
void printEventLog(const EventLog* log) {
    printf("Event log:\n");
    for (int i = 0; i < log->eventCount; i++) {
        printf("[%s] %s\n", ctime(&log->events[i].timestamp), log->events[i].message);
    }
}