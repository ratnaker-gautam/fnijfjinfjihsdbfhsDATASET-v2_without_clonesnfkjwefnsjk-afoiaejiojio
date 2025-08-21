//Falcon-180B DATASET v1.0 Category: System event logger ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LOG_SIZE 1000

// Structure to hold event information
typedef struct {
    char event_type[50];
    char event_description[200];
    time_t event_timestamp;
} Event;

// Function to add an event to the log
void add_event(Event* event_log, int event_log_size, int* event_log_count, char* event_type, char* event_description) {
    // Check if the log is full
    if (*event_log_count >= MAX_LOG_SIZE) {
        printf("Error: Event log is full.\n");
        return;
    }

    // Add the event to the log
    strcpy(event_log[*event_log_count].event_type, event_type);
    strcpy(event_log[*event_log_count].event_description, event_description);
    event_log[*event_log_count].event_timestamp = time(NULL);

    // Increment the event count
    (*event_log_count)++;
}

// Function to print the event log
void print_event_log(Event* event_log, int event_log_size, int event_log_count) {
    printf("Event Log:\n");
    printf("--------------------\n");
    for (int i = 0; i < event_log_count; i++) {
        printf("%s - %s - %s\n", event_log[i].event_type, event_log[i].event_description, ctime(&event_log[i].event_timestamp));
    }
    printf("--------------------\n");
}

int main() {
    // Initialize event log
    Event event_log[MAX_LOG_SIZE];
    int event_log_count = 0;

    // Add some events to the log
    add_event(event_log, MAX_LOG_SIZE, &event_log_count, "Startup", "Program started");
    add_event(event_log, MAX_LOG_SIZE, &event_log_count, "Info", "Some information");
    add_event(event_log, MAX_LOG_SIZE, &event_log_count, "Warning", "Something might be wrong");
    add_event(event_log, MAX_LOG_SIZE, &event_log_count, "Error", "Something went wrong");

    // Print the event log
    print_event_log(event_log, MAX_LOG_SIZE, event_log_count);

    return 0;
}