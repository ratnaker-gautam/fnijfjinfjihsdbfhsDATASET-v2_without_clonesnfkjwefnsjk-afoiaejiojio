//Falcon-180B DATASET v1.0 Category: System event logger ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define LOG_FILE_NAME "event_log.txt"
#define LOG_ENTRY_SIZE 1024
#define MAX_LOG_ENTRIES 1000

typedef struct {
    time_t timestamp;
    char message[LOG_ENTRY_SIZE];
} LogEntry;

LogEntry log_entries[MAX_LOG_ENTRIES];
int num_log_entries = 0;

void log_event(const char* message) {
    if (num_log_entries >= MAX_LOG_ENTRIES) {
        fprintf(stderr, "Error: Log is full, cannot add new entry.\n");
        return;
    }

    time_t now = time(NULL);
    strftime(log_entries[num_log_entries].message, LOG_ENTRY_SIZE, "%Y-%m-%d %H:%M:%S", localtime(&now));
    strcat(log_entries[num_log_entries].message, ": ");
    strcat(log_entries[num_log_entries].message, message);
    num_log_entries++;
}

void write_log_to_file() {
    FILE* log_file = fopen(LOG_FILE_NAME, "w");
    if (log_file == NULL) {
        fprintf(stderr, "Error: Could not open log file for writing.\n");
        return;
    }

    for (int i = 0; i < num_log_entries; i++) {
        fprintf(log_file, "%s\n", log_entries[i].message);
    }

    fclose(log_file);
}

int main() {
    log_event("Program started");

    // Example events
    log_event("Button clicked");
    log_event("File saved");
    log_event("Connection established");

    write_log_to_file();

    return 0;
}