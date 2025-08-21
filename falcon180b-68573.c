//Falcon-180B DATASET v1.0 Category: System event logger ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_EVENTS 100

typedef struct {
    time_t timestamp;
    char event_type[50];
    char event_message[200];
} Event;

void log_event(Event* event) {
    FILE* log_file = fopen("event_log.txt", "a");
    if (log_file == NULL) {
        printf("Error: could not open event log file\n");
        return;
    }

    fprintf(log_file, "Timestamp: %s\n", ctime(&event->timestamp));
    fprintf(log_file, "Event Type: %s\n", event->event_type);
    fprintf(log_file, "Event Message: %s\n\n", event->event_message);

    fclose(log_file);
}

int main() {
    Event events[MAX_EVENTS];
    int num_events = 0;

    while (1) {
        char input[200];
        printf("Enter an event (or type 'exit' to quit):\n");
        fgets(input, sizeof(input), stdin);

        if (strcmp(input, "exit") == 0) {
            break;
        }

        strtok(input, ":");
        strcpy(events[num_events].event_type, input);

        strtok(NULL, ":");
        strcpy(events[num_events].event_message, input);

        time_t now = time(NULL);
        events[num_events].timestamp = now;

        log_event(&events[num_events]);

        num_events++;
        if (num_events == MAX_EVENTS) {
            printf("Event log is full. Exiting program.\n");
            break;
        }
    }

    return 0;
}