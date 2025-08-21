//Falcon-180B DATASET v1.0 Category: System event logger ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_EVENTS 100
#define EVENT_LENGTH 50
#define TIMESTAMP_LENGTH 20

typedef struct {
    char event[EVENT_LENGTH];
    char timestamp[TIMESTAMP_LENGTH];
} Event;

void addEvent(Event* events, int count, const char* event) {
    if (count >= MAX_EVENTS) {
        printf("Event buffer full.\n");
        return;
    }

    strcpy(events[count].event, event);
    time_t now = time(NULL);
    strftime(events[count].timestamp, TIMESTAMP_LENGTH, "%Y-%m-%d %H:%M:%S", localtime(&now));

    printf("Added event: %s at %s\n", events[count].event, events[count].timestamp);
}

void printEvents(Event* events, int count) {
    printf("Event log:\n");
    for (int i = 0; i < count; i++) {
        printf("%s - %s\n", events[i].event, events[i].timestamp);
    }
}

int main() {
    Event events[MAX_EVENTS];
    int eventCount = 0;

    addEvent(events, eventCount, "Program started");

    while (eventCount < MAX_EVENTS) {
        char input[EVENT_LENGTH];
        printf("Enter an event (or leave blank to exit): ");
        scanf("%s", input);

        if (strcmp(input, "") == 0) {
            break;
        }

        addEvent(events, eventCount, input);
    }

    printEvents(events, eventCount);

    return 0;
}