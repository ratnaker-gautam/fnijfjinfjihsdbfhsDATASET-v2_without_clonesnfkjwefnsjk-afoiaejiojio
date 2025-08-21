//Falcon-180B DATASET v1.0 Category: System event logger ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_EVENT_LENGTH 256
#define MAX_EVENTS 1000

typedef struct {
    char event[MAX_EVENT_LENGTH];
    time_t timestamp;
} Event;

int main() {
    FILE *event_file;
    char filename[MAX_EVENT_LENGTH];
    Event events[MAX_EVENTS];
    int event_count = 0;

    strcpy(filename, "event_log.txt");

    event_file = fopen(filename, "a");

    if (event_file == NULL) {
        printf("Error: Could not open event log file.\n");
        return 1;
    }

    while (1) {
        Event new_event;
        printf("Enter event to log (or press enter to exit):\n");
        fgets(new_event.event, MAX_EVENT_LENGTH, stdin);

        if (strlen(new_event.event) == 0) {
            break;
        }

        new_event.timestamp = time(NULL);

        if (event_count == MAX_EVENTS) {
            printf("Error: Event log is full.\n");
        } else {
            events[event_count] = new_event;
            event_count++;
        }
    }

    fclose(event_file);

    event_file = fopen(filename, "a");

    if (event_file == NULL) {
        printf("Error: Could not open event log file.\n");
        return 1;
    }

    for (int i = 0; i < event_count; i++) {
        fprintf(event_file, "%s - %ld\n", events[i].event, events[i].timestamp);
    }

    fclose(event_file);

    return 0;
}