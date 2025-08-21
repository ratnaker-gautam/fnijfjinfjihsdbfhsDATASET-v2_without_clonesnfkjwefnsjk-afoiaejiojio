//Falcon-180B DATASET v1.0 Category: System event logger ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <sys/stat.h>

#define MAX_LOG_SIZE 1000 // Maximum number of events to be logged
#define LOG_FILE "sherlock.log" // Name of the log file

typedef struct {
    time_t timestamp;
    char event[100];
} log_event_t;

FILE *log_file; // Pointer to the log file
log_event_t log_buffer[MAX_LOG_SIZE]; // Buffer to store log events
int log_index = 0; // Index of the next event to be logged

void init_logger() {
    log_file = fopen(LOG_FILE, "a");
    if (!log_file) {
        fprintf(stderr, "Error: Failed to open log file.\n");
        exit(1);
    }
}

void log_event(char *event) {
    if (log_index >= MAX_LOG_SIZE) {
        fprintf(stderr, "Warning: Log buffer is full. Discarding old events.\n");
        log_index = 0;
    }

    strncpy(log_buffer[log_index].event, event, sizeof(log_buffer[log_index].event));
    log_buffer[log_index].timestamp = time(NULL);
    log_index++;

    fprintf(log_file, "%s\n", log_buffer[log_index - 1].event);
}

void close_logger() {
    fclose(log_file);
}

int main() {
    init_logger();

    log_event("Sherlock Holmes started investigating a new case.");

    sleep(2);

    log_event("Found a clue at the crime scene.");

    sleep(3);

    log_event("Interrogated suspects.");

    sleep(4);

    log_event("Solved the mystery!");

    close_logger();

    return 0;
}