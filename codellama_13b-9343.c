//Code Llama-13B DATASET v1.0 Category: System event logger ; Style: relaxed
// EventLogger.c

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EVENTS 100

typedef struct {
    char event_name[100];
    char event_description[100];
    char event_timestamp[20];
} Event;

void print_event(Event event) {
    printf("Event Name: %s\n", event.event_name);
    printf("Event Description: %s\n", event.event_description);
    printf("Event Timestamp: %s\n", event.event_timestamp);
}

void log_event(Event event) {
    FILE *fp = fopen("event.log", "a");
    fprintf(fp, "Event Name: %s\n", event.event_name);
    fprintf(fp, "Event Description: %s\n", event.event_description);
    fprintf(fp, "Event Timestamp: %s\n", event.event_timestamp);
    fclose(fp);
}

int main() {
    Event event1;
    strcpy(event1.event_name, "System Start");
    strcpy(event1.event_description, "The system has started.");
    strcpy(event1.event_timestamp, "12:00:00");
    log_event(event1);

    Event event2;
    strcpy(event2.event_name, "System Shutdown");
    strcpy(event2.event_description, "The system has shut down.");
    strcpy(event2.event_timestamp, "18:00:00");
    log_event(event2);

    printf("Event Log:\n");
    FILE *fp = fopen("event.log", "r");
    char line[1024];
    while (fgets(line, sizeof(line), fp) != NULL) {
        printf("%s", line);
    }
    fclose(fp);
    return 0;
}