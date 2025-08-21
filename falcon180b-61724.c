//Falcon-180B DATASET v1.0 Category: System event logger ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_EVENT_LENGTH 1024
#define MAX_EVENTS 1000
#define EVENT_FILE "event_log.txt"

typedef struct {
    char event[MAX_EVENT_LENGTH];
    time_t timestamp;
} Event;

int main() {
    FILE *eventFile = fopen(EVENT_FILE, "a");
    if (eventFile == NULL) {
        printf("Error: Unable to open event log file.\n");
        return 1;
    }

    Event events[MAX_EVENTS];
    int eventCount = 0;

    while (eventCount < MAX_EVENTS) {
        printf("Enter event (or press enter to stop):\n");
        fflush(stdout);
        char input[MAX_EVENT_LENGTH];
        fgets(input, MAX_EVENT_LENGTH, stdin);

        if (strlen(input) == 0) {
            break;
        }

        strcpy(events[eventCount].event, input);
        events[eventCount].timestamp = time(NULL);
        eventCount++;
    }

    fclose(eventFile);

    eventFile = fopen(EVENT_FILE, "a");
    if (eventFile == NULL) {
        printf("Error: Unable to open event log file.\n");
        return 1;
    }

    for (int i = 0; i < eventCount; i++) {
        fprintf(eventFile, "%s - %ld\n", events[i].event, events[i].timestamp);
    }

    fclose(eventFile);

    printf("Event log saved to %s.\n", EVENT_FILE);

    return 0;
}