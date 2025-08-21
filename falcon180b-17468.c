//Falcon-180B DATASET v1.0 Category: System event logger ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <stdbool.h>

#define MAX_LOG_SIZE 1000
#define MAX_EVENT_SIZE 100

// Struct to hold event information
typedef struct {
    char type[MAX_EVENT_SIZE];
    char message[MAX_EVENT_SIZE];
    time_t timestamp;
} Event;

// Struct to hold log information
typedef struct {
    int numEvents;
    Event events[MAX_LOG_SIZE];
} Log;

// Function to initialize a log
void logInit(Log* log) {
    log->numEvents = 0;
}

// Function to add an event to the log
void logAddEvent(Log* log, const char* eventType, const char* eventMessage) {
    if (log->numEvents >= MAX_LOG_SIZE) {
        printf("Log is full, cannot add event.\n");
        return;
    }

    Event newEvent;
    strncpy(newEvent.type, eventType, MAX_EVENT_SIZE);
    strncpy(newEvent.message, eventMessage, MAX_EVENT_SIZE);
    newEvent.timestamp = time(NULL);

    log->events[log->numEvents++] = newEvent;
}

// Function to print the log
void logPrint(Log* log) {
    if (log->numEvents == 0) {
        printf("Log is empty.\n");
        return;
    }

    printf("Log:\n");
    for (int i = 0; i < log->numEvents; i++) {
        printf("Type: %s\nMessage: %s\nTimestamp: %s\n", log->events[i].type, log->events[i].message, ctime(&log->events[i].timestamp));
    }
}

// Main function
int main() {
    Log log;
    logInit(&log);

    logAddEvent(&log, "Info", "Program started");
    logAddEvent(&log, "Warning", "Memory usage is high");
    logAddEvent(&log, "Error", "File not found");

    logPrint(&log);

    return 0;
}