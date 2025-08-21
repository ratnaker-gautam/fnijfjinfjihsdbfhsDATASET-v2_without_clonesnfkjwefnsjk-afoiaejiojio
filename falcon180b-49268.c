//Falcon-180B DATASET v1.0 Category: System event logger ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LOG_SIZE 1000
#define MAX_EVENT_SIZE 100

// Struct to store event information
typedef struct {
    char event_type[MAX_EVENT_SIZE];
    char event_message[MAX_EVENT_SIZE];
    time_t event_time;
} Event;

// Struct to store the log
typedef struct {
    Event events[MAX_LOG_SIZE];
    int num_events;
} Log;

// Function to log an event
void log_event(Log* log, char* event_type, char* event_message) {
    time_t current_time = time(NULL);
    strftime(event_message, MAX_EVENT_SIZE, "%Y-%m-%d %H:%M:%S", localtime(&current_time));
    strcpy(log->events[log->num_events].event_type, event_type);
    strcpy(log->events[log->num_events].event_message, event_message);
    log->events[log->num_events].event_time = current_time;
    log->num_events++;
}

// Function to print the log
void print_log(Log* log) {
    printf("Log:\n");
    for (int i = 0; i < log->num_events; i++) {
        printf("Event Type: %s\n", log->events[i].event_type);
        printf("Event Message: %s\n", log->events[i].event_message);
        printf("Event Time: %s\n", ctime(&log->events[i].event_time));
        printf("\n");
    }
}

// Main function
int main() {
    Log log;
    log.num_events = 0;

    // Log some events
    log_event(&log, "INFO", "Program started");
    log_event(&log, "WARNING", "Memory usage is high");
    log_event(&log, "ERROR", "File not found");

    // Print the log
    print_log(&log);

    return 0;
}