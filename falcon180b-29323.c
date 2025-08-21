//Falcon-180B DATASET v1.0 Category: System event logger ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_LOG_SIZE 100
#define EVENT_LOG_FILE "event_log.txt"

typedef struct {
    char event_type[20];
    char event_message[80];
    time_t event_time;
} EventLog;

FILE *event_log_file;

void initialize_event_log() {
    event_log_file = fopen(EVENT_LOG_FILE, "a");
    if (event_log_file == NULL) {
        printf("Error: unable to open event log file.\n");
        exit(1);
    }
}

void log_event(char *event_type, char *event_message) {
    EventLog event_log;
    strcpy(event_log.event_type, event_type);
    strcpy(event_log.event_message, event_message);
    time(&event_log.event_time);

    fprintf(event_log_file, "%s - %s - %s\n", ctime(&event_log.event_time), event_log.event_type, event_log.event_message);

    fflush(event_log_file);
}

void close_event_log() {
    fclose(event_log_file);
}

int main() {
    initialize_event_log();

    log_event("Information", "Program started.");

    int i;
    for (i = 0; i < MAX_LOG_SIZE; i++) {
        log_event("Debug", "Debug message #");
    }

    log_event("Warning", "Program exceeded maximum log size.");

    close_event_log();

    return 0;
}