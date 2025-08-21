//Falcon-180B DATASET v1.0 Category: System event logger ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// define event types
#define EVENT_INFO 0
#define EVENT_WARNING 1
#define EVENT_ERROR 2

// define event structure
typedef struct {
    time_t timestamp;
    int type;
    char message[256];
} Event;

// define event log
typedef struct {
    FILE *file;
    int count;
} EventLog;

// initialize event log
void event_log_init(EventLog *log, const char *filename) {
    log->file = fopen(filename, "w");
    if (log->file == NULL) {
        fprintf(stderr, "Error: Could not open event log file '%s'\n", filename);
        exit(1);
    }
    log->count = 0;
}

// log event
void event_log(EventLog *log, int type, const char *message) {
    Event event = { time(NULL), type, message };
    fprintf(log->file, "%s\n", ctime(&event.timestamp));
    fprintf(log->file, "%d: %s\n", event.type, event.message);
    fflush(log->file);
    log->count++;
}

// close event log
void event_log_close(EventLog *log) {
    fclose(log->file);
}

// main program
int main() {
    // initialize event log
    EventLog log;
    event_log_init(&log, "event.log");
    
    // log some events
    event_log(&log, EVENT_INFO, "Program started");
    sleep(1);
    event_log(&log, EVENT_WARNING, "Warning: Something might go wrong");
    sleep(1);
    event_log(&log, EVENT_ERROR, "Error: Something went wrong");
    
    // close event log
    event_log_close(&log);
    
    return 0;
}