//Falcon-180B DATASET v1.0 Category: System event logger ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_EVENTS 100
#define EVENT_LOG_FILE "event_log.txt"

typedef struct {
    char event_type[50];
    char event_message[200];
    time_t event_time;
} event_t;

FILE *event_log_file;
event_t event_buffer[MAX_EVENTS];
int event_buffer_index = 0;

void log_event(char *event_type, char *event_message) {
    if (event_buffer_index >= MAX_EVENTS) {
        printf("Event buffer is full, cannot log event.\n");
        return;
    }

    strcpy(event_buffer[event_buffer_index].event_type, event_type);
    strcpy(event_buffer[event_buffer_index].event_message, event_message);
    event_buffer[event_buffer_index].event_time = time(NULL);

    event_buffer_index++;
}

void write_event_log() {
    if (event_buffer_index == 0) {
        printf("No events to write to log file.\n");
        return;
    }

    event_log_file = fopen(EVENT_LOG_FILE, "w");

    if (event_log_file == NULL) {
        printf("Error opening event log file for writing.\n");
        return;
    }

    for (int i = 0; i < event_buffer_index; i++) {
        fprintf(event_log_file, "Event Type: %s\nEvent Message: %s\nEvent Time: %s\n\n",
                event_buffer[i].event_type, event_buffer[i].event_message, ctime(&event_buffer[i].event_time));
    }

    fclose(event_log_file);
    printf("Event log written to file.\n");
}

int main() {
    event_log_file = fopen(EVENT_LOG_FILE, "w");

    if (event_log_file == NULL) {
        printf("Error opening event log file.\n");
        return 1;
    }

    fclose(event_log_file);

    log_event("System Start", "Program started successfully.");
    log_event("User Login", "User John Doe logged in.");
    log_event("File Open", "Opened file example.txt for reading.");
    log_event("File Write", "Wrote data to file example.txt.");
    log_event("System Shutdown", "Program terminated successfully.");

    write_event_log();

    return 0;
}