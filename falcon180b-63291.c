//Falcon-180B DATASET v1.0 Category: System event logger ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_EVENTS 100
#define EVENT_SIZE 256

typedef struct {
    char event_type[EVENT_SIZE];
    char event_message[EVENT_SIZE];
    time_t event_time;
} Event;

FILE *event_log_file;
Event events[MAX_EVENTS];
int num_events = 0;

void open_log_file() {
    event_log_file = fopen("event_log.txt", "a");
    if (event_log_file == NULL) {
        printf("Error opening event log file.\n");
        exit(1);
    }
}

void write_event(Event event) {
    fprintf(event_log_file, "Event Type: %s\n", event.event_type);
    fprintf(event_log_file, "Event Message: %s\n", event.event_message);
    fprintf(event_log_file, "Event Time: %s\n\n", ctime(&event.event_time));
}

void close_log_file() {
    fclose(event_log_file);
}

void log_event(char *event_type, char *event_message) {
    if (num_events >= MAX_EVENTS) {
        printf("Event log is full.\n");
        return;
    }

    Event event;
    strcpy(event.event_type, event_type);
    strcpy(event.event_message, event_message);
    time(&event.event_time);

    write_event(event);
    num_events++;
}

int main() {
    open_log_file();

    log_event("Program Start", "Program started successfully");

    // Your program code goes here

    log_event("Program End", "Program ended successfully");

    close_log_file();

    return 0;
}