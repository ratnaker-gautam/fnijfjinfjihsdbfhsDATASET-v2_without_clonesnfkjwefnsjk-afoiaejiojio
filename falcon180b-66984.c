//Falcon-180B DATASET v1.0 Category: System event logger ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define LOG_FILE "event_log.txt"
#define MAX_LOG_ENTRIES 1000
#define LOG_ENTRY_SIZE 256

typedef struct {
    char event_type[16];
    char event_message[LOG_ENTRY_SIZE - 16];
    time_t timestamp;
} log_entry_t;

log_entry_t log_entries[MAX_LOG_ENTRIES];
int num_entries = 0;

void log_event(char* event_type, char* event_message) {
    time_t current_time = time(NULL);
    struct tm* current_tm = localtime(&current_time);

    strftime(log_entries[num_entries].event_type, 16, "%Y-%m-%d %H:%M:%S", current_tm);
    strncpy(log_entries[num_entries].event_message, event_message, LOG_ENTRY_SIZE - 16);
    log_entries[num_entries].timestamp = current_time;

    num_entries++;

    if (num_entries >= MAX_LOG_ENTRIES) {
        num_entries = 0;
    }
}

void write_log_to_file() {
    FILE* log_file = fopen(LOG_FILE, "w");

    if (log_file == NULL) {
        printf("Error: Could not open log file.\n");
        return;
    }

    for (int i = 0; i < num_entries; i++) {
        fprintf(log_file, "%s\n", log_entries[i].event_type);
    }

    fclose(log_file);
}

int main() {
    log_event("Program started", "");

    // Example event logging
    log_event("Button clicked", "User clicked the Save button");
    log_event("File opened", "Opened file: example.txt");
    log_event("File saved", "Saved file: example.txt");

    // Write log to file and clear entries
    write_log_to_file();

    return 0;
}