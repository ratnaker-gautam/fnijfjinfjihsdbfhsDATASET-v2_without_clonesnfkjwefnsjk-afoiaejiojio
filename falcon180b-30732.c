//Falcon-180B DATASET v1.0 Category: System event logger ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_EVENT_LENGTH 1024 // Maximum length of an event message
#define MAX_EVENTS 1000 // Maximum number of events to store

// Event structure
typedef struct {
    char message[MAX_EVENT_LENGTH]; // Event message
    time_t timestamp; // Event timestamp
} Event;

// Event log structure
typedef struct {
    Event events[MAX_EVENTS]; // Array of events
    int numEvents; // Number of events in the log
} EventLog;

// Function prototypes
void initEventLog(EventLog* log);
void addEvent(EventLog* log, const char* message);
void printEventLog(const EventLog* log);

// Main function
int main() {
    EventLog log;
    initEventLog(&log);

    addEvent(&log, "Program started");

    //...

    addEvent(&log, "Program ended");

    printEventLog(&log);

    return 0;
}

// Initializes an event log
void initEventLog(EventLog* log) {
    log->numEvents = 0;
}

// Adds an event to the log
void addEvent(EventLog* log, const char* message) {
    if (log->numEvents >= MAX_EVENTS) {
        printf("Error: Event log is full\n");
        return;
    }

    strncpy(log->events[log->numEvents].message, message, MAX_EVENT_LENGTH);
    log->events[log->numEvents].timestamp = time(NULL);
    log->numEvents++;
}

// Prints the event log
void printEventLog(const EventLog* log) {
    printf("Event log:\n");
    printf("--------------------\n");

    for (int i = 0; i < log->numEvents; i++) {
        printf("%s (%ld)\n", log->events[i].message, log->events[i].timestamp);
    }

    printf("--------------------\n");
}