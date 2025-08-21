//Falcon-180B DATASET v1.0 Category: System event logger ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_EVENT_SIZE 1024
#define MAX_EVENTS 1000
#define EVENT_FILE "event.log"

typedef struct {
    char event[MAX_EVENT_SIZE];
    time_t timestamp;
} Event;

int main() {
    FILE *event_file;
    char event_buffer[MAX_EVENT_SIZE];
    Event events[MAX_EVENTS];
    int num_events = 0;
    int i = 0;

    event_file = fopen(EVENT_FILE, "a");
    if (event_file == NULL) {
        printf("Error opening event file.\n");
        exit(1);
    }

    while (fgets(event_buffer, MAX_EVENT_SIZE, stdin)!= NULL) {
        strcpy(events[num_events].event, event_buffer);
        events[num_events].timestamp = time(NULL);
        num_events++;

        if (num_events >= MAX_EVENTS) {
            break;
        }
    }

    fclose(event_file);
    event_file = fopen(EVENT_FILE, "a");

    if (num_events > 0) {
        fprintf(event_file, "Timestamp\tEvent\n");
    }

    for (i = 0; i < num_events; i++) {
        fprintf(event_file, "%ld\t%s\n", events[i].timestamp, events[i].event);
    }

    fclose(event_file);

    return 0;
}