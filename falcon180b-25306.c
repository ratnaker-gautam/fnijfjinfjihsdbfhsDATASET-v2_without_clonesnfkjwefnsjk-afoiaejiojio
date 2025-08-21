//Falcon-180B DATASET v1.0 Category: Intrusion detection system ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_EVENTS 1000
#define EVENT_SIZE 100

// Struct to hold event information
typedef struct {
    time_t timestamp;
    char *description;
} Event;

// Struct to hold the event log
typedef struct {
    Event events[MAX_EVENTS];
    int num_events;
} EventLog;

// Function to initialize the event log
void init_event_log(EventLog *log) {
    log->num_events = 0;
}

// Function to add an event to the event log
void add_event(EventLog *log, time_t timestamp, char *description) {
    if (log->num_events >= MAX_EVENTS) {
        printf("Event log is full, cannot add event.\n");
        return;
    }
    
    Event event = {timestamp, description};
    memcpy(&log->events[log->num_events], &event, sizeof(Event));
    log->num_events++;
}

// Function to print the event log
void print_event_log(EventLog *log) {
    printf("Event log:\n");
    for (int i = 0; i < log->num_events; i++) {
        printf("%s - %s\n", ctime(&log->events[i].timestamp), log->events[i].description);
    }
}

// Function to check if an event has occurred within a certain time frame
int check_event(EventLog *log, time_t start_time, time_t end_time, char *description) {
    int num_matches = 0;
    
    for (int i = 0; i < log->num_events; i++) {
        if ((log->events[i].timestamp >= start_time) && (log->events[i].timestamp <= end_time) && (strcmp(log->events[i].description, description) == 0)) {
            num_matches++;
        }
    }
    
    return num_matches;
}

int main() {
    EventLog event_log;
    init_event_log(&event_log);
    
    add_event(&event_log, time(NULL), "User logged in");
    add_event(&event_log, time(NULL) + 60, "File accessed");
    add_event(&event_log, time(NULL) + 120, "User logged out");
    
    print_event_log(&event_log);
    
    int num_matches = check_event(&event_log, time(NULL) - 180, time(NULL) + 180, "User logged in");
    printf("Number of matches for 'User logged in' event: %d\n", num_matches);
    
    return 0;
}