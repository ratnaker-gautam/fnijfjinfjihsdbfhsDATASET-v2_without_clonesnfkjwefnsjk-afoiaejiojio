//Falcon-180B DATASET v1.0 Category: System event logger ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_EVENTS 1000
#define EVENT_SIZE 64

typedef struct {
    char message[EVENT_SIZE];
    time_t timestamp;
} Event;

Event events[MAX_EVENTS];
int eventCount = 0;

void logEvent(char* message) {
    if (eventCount >= MAX_EVENTS) {
        printf("Event buffer full. Discarding event: %s\n", message);
        return;
    }

    strncpy(events[eventCount].message, message, EVENT_SIZE - 1);
    events[eventCount].message[EVENT_SIZE - 1] = '\0';

    time(&events[eventCount].timestamp);

    eventCount++;
}

void printEvents() {
    printf("Event Log:\n");
    printf("---------------------------\n");

    for (int i = 0; i < eventCount; i++) {
        printf("%s - %s\n", ctime(&events[i].timestamp), events[i].message);
    }
}

int main() {
    logEvent("Sherlock Holmes started investigating a new case.");
    logEvent("Watson joined the investigation.");
    logEvent("Found a clue at the crime scene.");
    logEvent("Interrogated suspects.");
    logEvent("Solved the case!");

    printEvents();

    return 0;
}