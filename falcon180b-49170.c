//Falcon-180B DATASET v1.0 Category: System event logger ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LOG_ENTRIES 1000
#define LOG_FILE "system_event_log.txt"

typedef struct {
    char event[256];
    char details[512];
    time_t timestamp;
} log_entry;

int log_count = 0;
log_entry log_entries[MAX_LOG_ENTRIES];

void log_event(char* event, char* details) {
    if (log_count >= MAX_LOG_ENTRIES) {
        printf("Log is full, cannot log event: %s\n", event);
        return;
    }

    strncpy(log_entries[log_count].event, event, 256);
    strncpy(log_entries[log_count].details, details, 512);
    log_entries[log_count].timestamp = time(NULL);

    log_count++;
}

void write_to_file() {
    FILE* log_file = fopen(LOG_FILE, "w");

    if (log_file == NULL) {
        printf("Could not open log file for writing.\n");
        return;
    }

    for (int i = 0; i < log_count; i++) {
        fprintf(log_file, "Event: %s\nDetails: %s\nTimestamp: %s\n\n", log_entries[i].event, log_entries[i].details, ctime(&log_entries[i].timestamp));
    }

    fclose(log_file);
    printf("Log written to file.\n");
}

void read_from_file() {
    FILE* log_file = fopen(LOG_FILE, "r");

    if (log_file == NULL) {
        printf("Could not open log file for reading.\n");
        return;
    }

    char buffer[1024];

    while (fgets(buffer, 1024, log_file)!= NULL) {
        printf("%s", buffer);
    }

    fclose(log_file);
}

int main() {
    log_event("Program started", "");
    sleep(2);

    log_event("Variable initialized", "Variable name: x, Value: 10");
    sleep(2);

    log_event("Function called", "Function name: printf, Parameters: Hello, World!");
    sleep(2);

    write_to_file();
    read_from_file();

    return 0;
}