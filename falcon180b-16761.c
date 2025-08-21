//Falcon-180B DATASET v1.0 Category: System event logger ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_EVENT_NUM 1000
#define EVENT_LOG_FILE "event_log.txt"

typedef struct {
    char event_type[50];
    char event_description[200];
    time_t event_time;
} Event;

FILE *event_log_file;
int event_count = 0;

void init_event_log() {
    event_log_file = fopen(EVENT_LOG_FILE, "w");
    if (event_log_file == NULL) {
        printf("Error: Failed to open event log file.\n");
        exit(1);
    }
}

void log_event(char *event_type, char *event_description) {
    if (event_count >= MAX_EVENT_NUM) {
        printf("Error: Event log is full.\n");
        return;
    }

    Event event;
    strcpy(event.event_type, event_type);
    strcpy(event.event_description, event_description);
    event.event_time = time(NULL);

    fprintf(event_log_file, "Event Type: %s\nEvent Description: %s\nEvent Time: %s",
            event.event_type, event.event_description, ctime(&event.event_time));

    event_count++;
}

void close_event_log() {
    fclose(event_log_file);
}

int main() {
    init_event_log();

    log_event("System Start", "The system has started.");

    sleep(1);

    log_event("User Login", "A user has logged in.");

    sleep(2);

    log_event("File Created", "A file has been created.");

    sleep(3);

    log_event("System Shutdown", "The system is shutting down.");

    close_event_log();

    return 0;
}