//Falcon-180B DATASET v1.0 Category: System event logger ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define EVENT_LOG_FILE "event_log.txt"
#define EVENT_LOG_MAX_SIZE 100000 // 100 KB

typedef struct {
    char event_type[20];
    char event_message[200];
    time_t event_timestamp;
} EventLogEntry;

FILE *event_log_file = NULL;
EventLogEntry event_log_entries[EVENT_LOG_MAX_SIZE];
int event_log_entry_count = 0;

void init_event_log() {
    event_log_file = fopen(EVENT_LOG_FILE, "w");
    if (event_log_file == NULL) {
        printf("Error: failed to open event log file.\n");
        exit(1);
    }
    memset(event_log_entries, 0, sizeof(event_log_entries));
    event_log_entry_count = 0;
}

void log_event(const char *event_type, const char *event_message) {
    if (event_log_entry_count >= EVENT_LOG_MAX_SIZE) {
        printf("Warning: event log is full.\n");
        return;
    }

    strncpy(event_log_entries[event_log_entry_count].event_type, event_type, 19);
    strncpy(event_log_entries[event_log_entry_count].event_message, event_message, 199);
    event_log_entries[event_log_entry_count].event_timestamp = time(NULL);

    event_log_entry_count++;

    fprintf(event_log_file, "%s - %s\n", event_log_entries[event_log_entry_count - 1].event_type, event_log_entries[event_log_entry_count - 1].event_message);
    fflush(event_log_file);
}

void close_event_log() {
    fclose(event_log_file);
}

int main() {
    init_event_log();

    log_event("Program started", "Starting the program...");

    printf("Hello, world!\n");

    log_event("Message", "Printed 'Hello, world!' to the console.");

    int x = 5;
    int y = 7;
    int z = x + y;

    log_event("Calculation", "Calculated the sum of 5 and 7.");

    close_event_log();

    return 0;
}