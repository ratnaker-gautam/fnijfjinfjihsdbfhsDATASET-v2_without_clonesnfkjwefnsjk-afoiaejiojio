//Falcon-180B DATASET v1.0 Category: System event logger ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_EVENT_SIZE 100
#define MAX_EVENTS 1000

typedef struct {
    time_t timestamp;
    char event_type[MAX_EVENT_SIZE];
    char event_message[MAX_EVENT_SIZE];
} event_t;

FILE *log_file;
event_t events[MAX_EVENTS];
int num_events = 0;

void initialize_logger() {
    log_file = fopen("event_log.txt", "w");
    if (log_file == NULL) {
        printf("Error: could not open log file.\n");
        exit(1);
    }
}

void log_event(char *event_type, char *event_message) {
    if (num_events >= MAX_EVENTS) {
        printf("Error: event buffer is full.\n");
        return;
    }

    event_t *current_event = &events[num_events];
    strncpy(current_event->event_type, event_type, MAX_EVENT_SIZE);
    strncpy(current_event->event_message, event_message, MAX_EVENT_SIZE);

    time_t now = time(NULL);
    strftime(current_event->timestamp, 20, "%Y-%m-%d %H:%M:%S", localtime(&now));

    num_events++;
}

void write_to_log() {
    for (int i = 0; i < num_events; i++) {
        fprintf(log_file, "%s %s\n", events[i].timestamp, events[i].event_type);
        fprintf(log_file, "%s\n", events[i].event_message);
        fprintf(log_file, "\n");
    }

    fclose(log_file);
}

int main() {
    initialize_logger();

    log_event("System start", "The program has started.");
    log_event("User input", "The user has entered some data.");
    log_event("System error", "An error has occurred in the system.");

    write_to_log();

    return 0;
}