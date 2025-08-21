//Falcon-180B DATASET v1.0 Category: System event logger ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_EVENT_SIZE 1024
#define MAX_LOG_SIZE 1000
#define MAX_LOG_EVENTS 100

// Struct to hold event information
typedef struct {
    time_t timestamp;
    char message[MAX_EVENT_SIZE];
} Event;

// Struct to hold log information
typedef struct {
    FILE *file;
    Event events[MAX_LOG_SIZE];
    int num_events;
} Log;

// Function to create a new log file
void create_log_file(Log *log) {
    log->file = fopen("event_log.txt", "w");
    if (log->file == NULL) {
        printf("Error: could not create log file.\n");
        exit(1);
    }
    log->num_events = 0;
}

// Function to add an event to the log
void add_event(Log *log, const char *message) {
    if (log->num_events >= MAX_LOG_EVENTS) {
        printf("Error: log is full.\n");
        return;
    }
    time_t timestamp = time(NULL);
    strncpy(log->events[log->num_events].message, message, MAX_EVENT_SIZE);
    log->events[log->num_events].timestamp = timestamp;
    log->num_events++;
}

// Function to save the log to disk
void save_log(Log *log) {
    if (log->num_events == 0) {
        printf("No events to save.\n");
        return;
    }
    rewind(log->file);
    fprintf(log->file, "Timestamp\tMessage\n");
    for (int i = 0; i < log->num_events; i++) {
        fprintf(log->file, "%ld\t%s\n", log->events[i].timestamp, log->events[i].message);
    }
    fclose(log->file);
}

// Function to load the log from disk
void load_log(Log *log) {
    char line[MAX_EVENT_SIZE];
    rewind(log->file);
    while (fgets(line, MAX_EVENT_SIZE, log->file)!= NULL) {
        Event event;
        sscanf(line, "%ld\t%s", &event.timestamp, event.message);
        add_event(log, event.message);
    }
    fclose(log->file);
}

int main() {
    Log log;
    create_log_file(&log);
    add_event(&log, "Program started");
    add_event(&log, "Initialization complete");
    save_log(&log);
    load_log(&log);
    add_event(&log, "Event added after loading");
    save_log(&log);
    return 0;
}