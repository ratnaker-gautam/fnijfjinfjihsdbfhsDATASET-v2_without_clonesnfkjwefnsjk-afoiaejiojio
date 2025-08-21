//Falcon-180B DATASET v1.0 Category: System event logger ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/stat.h>

#define MAX_LOG_FILE_SIZE 1000000 // 1 MB

// Log file format:
// [timestamp] [event type] [event details]\n

typedef struct {
    char event_type[20];
    char event_details[100];
} LogEvent;

typedef struct {
    int num_events;
    LogEvent events[100];
} LogFile;

// Function to initialize the log file
void init_log_file(LogFile *log_file) {
    log_file->num_events = 0;
}

// Function to add an event to the log file
void add_event(LogFile *log_file, char *event_type, char *event_details) {
    if (log_file->num_events == 100) {
        printf("Log file is full. Cannot add more events.\n");
        return;
    }

    strncpy(log_file->events[log_file->num_events].event_type, event_type, 20);
    strncpy(log_file->events[log_file->num_events].event_details, event_details, 100);

    log_file->num_events++;
}

// Function to write the log file to disk
void write_log_file(LogFile *log_file, char *filename) {
    FILE *fp;
    int i;

    fp = fopen(filename, "w");

    if (fp == NULL) {
        printf("Error: Could not create log file.\n");
        return;
    }

    for (i = 0; i < log_file->num_events; i++) {
        fprintf(fp, "[%s] %s\n", ctime(&log_file->events[i].event_details[0]), log_file->events[i].event_type);
    }

    fclose(fp);
}

// Function to log an event
void log_event(LogFile *log_file, char *event_type, char *event_details) {
    time_t now;

    now = time(NULL);
    strftime(event_details, 20, "%Y-%m-%d %H:%M:%S", localtime(&now));

    add_event(log_file, event_type, event_details);
}

// Example usage
int main() {
    LogFile log_file;
    init_log_file(&log_file);

    log_event(&log_file, "Program started", "");
    log_event(&log_file, "Some event occurred", "Details of the event");
    log_event(&log_file, "Another event occurred", "Details of the event");

    write_log_file(&log_file, "example.log");

    return 0;
}